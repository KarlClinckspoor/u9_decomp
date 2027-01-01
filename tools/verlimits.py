#!/usr/bin/env python3
"""verlimits.py NEW OLD     (118jp 118)  function limits of a program without a debug table: writes config/versions/NEW/limits.tsv (address, size, how).
Walks the code from the start to the end. At each place (functions begin at multiples of 16) it takes the function of OLD that has the same
instructions there, addresses masked; the longest one, then the one nearest to the last found. Where none fits, the code is split at the first
return that no earlier branch passes (`split`). Pieces that OLD has outside its own debug table are recognised too and marked:
  same      a function of OLD's debug table       split   found by splitting: changed or new, the limit is a guess until it is compared
  row       has a row in OLD's manifest only      rest    code without a row in OLD: assembly, import stubs, C library, exception funclets
vercompare.py takes `same` and `split` as the function list of NEW."""
import collections, os, pickle, re, struct, sys
new, old = sys.argv[1:3]; os.environ["U9_VER"] = old
T = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, T); sys.argv = [sys.argv[0], old]
import mcheck, ver, vergaps, vercompare as vc
G, E = vc.PE(ver.ORIGS[old]), vc.PE(ver.ORIGS[new]); byte = lambda e, a, n: e.d[e.off(a):e.off(a) + n]
def split(e, a, end):
    """size of the function at a (tables behind it included); looks at a growing window, because capstone disassembles all it is given"""
    w = 0x400
    while True:
        n, whole = _split(e, a, end, min(end, a + w))
        if whole or a + w >= end: return n
        w *= 4
def _split(e, a, end, stop):
    far = q = a; whole = False
    for i in vc.md.disasm(byte(e, a, stop - a), a):
        q = i.address + i.size; tail = i.address >= far; m = None
        if i.mnemonic == "jmp" and (m := re.match(r"dword ptr \[\w+\*4 \+ (0x[0-9a-f]+)\]", i.op_str)):
            t = int(m[1], 16)
            if not q <= t < end: m = None
            else:
                for k in range(256):
                    v, = struct.unpack("<I", byte(e, t + 4 * k, 4))
                    if not a <= v < t: break
                    far = max(far, v)
        elif i.mnemonic[0] == "j" and i.op_str.startswith("0x"):
            t = int(i.op_str, 16)
            fill = tail and i.mnemonic == "jmp" and (q % 16 == 0 or byte(e, q, 16 - q % 16).strip(b"\x90") == b"")      # a jump to another function at the end
            if a <= t < end and not fill and (i.mnemonic != "jmp" or t - q < 0x2000): far = max(far, t)
        if i.mnemonic in ("ret", "jmp") and i.address >= far and not m: whole = True; break
    z = q
    while True:                                                          # tables of addresses, then bytes that are their index
        y = z
        while z + 4 <= end and a <= struct.unpack("<I", byte(e, z + (-z % 4), 4))[0] < z: z += -z % 4 + 4
        if z > q:
            while z < end and byte(e, z, 1)[0] < 0x40: z += 1
        if z == y: break
    return z - a, whole
U = {a: (n, "same") for a, n in vc.functions(old)}
for r in mcheck.load_manifest(ver.MANIFEST):
    if r["kind"] == "func" and r["size"]: U.setdefault(r["va"], (r["size"], "row"))
for q, end, prev in vergaps.gaps():
    a = (q + 15) & ~15
    while a < end:
        n = end - a if end - a > 100000 else split(G, a, end)
        if n <= 0: break
        U.setdefault(a, (n, "rest")); a = (a + n + 15) & ~15
tab = collections.defaultdict(list)
def fields(a, n):
    """places of the 4-byte branch targets and addresses in a function of OLD"""
    b = byte(G, a, n); p = a; F = []
    for i in vc.md.disasm(b, a):
        k = i.address - a; p = i.address + i.size
        if i.mnemonic in ("call", "jmp") and i.size == 5: F.append(k + 1); continue
        for o, z in ((i.disp_offset, i.disp_size), (i.imm_offset, i.imm_size)):
            if o and z == 4 and 0x401000 <= struct.unpack_from("<I", b, k + o)[0] < 0x1400000: F.append(k + o)
    return F + [k for k in range((p - a + 3) & ~3, n - 3, 4) if 0x401000 <= struct.unpack_from("<I", b, k)[0] < 0x800000]      # and the tables behind the code
def blank(b, F):
    b = bytearray(b)
    for k in F:
        if k < len(b): b[k:k + 4] = b"\0" * min(4, len(b) - k)
    return bytes(b)
CACHE = os.path.join(ver.ROOT, "build", f"limits_{old}.pickle"); key = sorted(U.items())                      # a minute to make, the same for every NEW
FL = None
if os.path.exists(CACHE):
    k, FL = pickle.load(open(CACHE, "rb")); FL = FL if k == key else None
if FL is None:
    vc.md.detail = True; FL = {a: fields(a, n) if n < 100000 else [] for a, (n, _) in U.items()}; vc.md.detail = False; pickle.dump((key, FL), open(CACHE, "wb"))
M = {a: blank(byte(G, a, n), FL[a]) for a, (n, _) in U.items()}
for a in U: tab[byte(G, a, 1)].append(a)
S = mcheck.sections(ver.ORIGS[new])[0]; a, end = S[2], S[2] + S[1]; out = []; skipped = []; last = 0x401000; final = max(a for a, (n, h) in U.items() if h == 'same'); cnt = collections.Counter()
while a < end:
    if byte(E, a, 16) in (b"\x90" * 16, b"\xcc" * 16, b"\0" * 16): a += 16; continue
    if out and out[-1][0] <= struct.unpack("<I", byte(E, a, 4))[0] < a:     # a table of the function before, behind fill
        p, n, how, c = out[-1]; z = a
        while p <= struct.unpack("<I", byte(E, z, 4))[0] < a: z += 4
        while byte(E, z, 1)[0] < 0x40: z += 1
        out[-1] = (p, z - p, "split" if how == "same" else how, c); a = (z + 15) & ~15; continue
    best = None; raw = byte(E, a, 16)
    for c in tab.get(raw[:1], ()):
        n = U[c][0]
        if a + n > end or not (FL[c] and FL[c][0] < 4) and raw[:min(4, n)] != M[c][:4] or n < 100000 and blank(raw[:n], FL[c][:5]) != M[c][:16]: continue
        if n > 100000:
            x, y = byte(E, a, n), M[c]; ok = x[:5] == y[:5] and sum(map(int.__eq__, x, y)) > .85 * n      # the assembly block: a tenth of it are addresses
        else: ok = blank(byte(E, a, n), FL[c]) == M[c]
        if ok and (a + n) % 16 and byte(E, a + n, 1)[0] not in (0x90, 0xCC, 0): ok = False
        if ok and (best is None or (n, -abs(c - last)) > (U[best][0], -abs(best - last))): best = c
    if best: n, how = U[best]; last = best
    else: n, how = split(E, a, end), "split"
    if n <= 0: skipped.append(a); a += 16; continue
    out.append((a, n, how, best or 0)); cnt[how] += 1; cnt[how, "B"] += n; a = (a + n + 15) & ~15
    if best == final: break                                              # behind it only exception funclets, not aligned
P = os.path.join(ver.ROOT, "config", "versions", new); os.makedirs(P, exist_ok=True)
with open(os.path.join(P, "limits.tsv"), "w") as f:
    f.write(f"# tools/verlimits.py {new} {old}: function limits, this program has no debug table\naddress\tsize\thow\told\n")
    for a, n, h, c in out: f.write(f"{a:06X}\t{n}\t{h}\t{c:06X}\n" if c else f"{a:06X}\t{n}\t{h}\t\n")
print(old, collections.Counter(h for _, h in U.values())); print(new, dict(cnt)); got = collections.Counter(c for *_, c in out)
print("places without code:", *(f"{x:X}" for x in skipped[:12]), len(skipped)); print("functions of", old, "without a partner:", sum(1 for c, (n, h) in U.items() if h == "same" and not got[c]), "used twice:", sum(v > 1 for c, v in got.items() if c))
