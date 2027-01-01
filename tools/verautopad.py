#!/usr/bin/env python3
"""U9_VER=118jp verautopad.py [-w] [-n 0-40] [-c U9_JP] FILE[@ADDR]..   unused names that make ALL functions of a file match
For each count the names stand before the first #include, or with @ADDR before the function with that address (of this version); one compile, no link.
All functions of the file that have a row are compared, addresses masked. Prints the counts with the fewest open functions; -w writes the block
(under #ifdef of -c, default U9_JP) if no function is open any more, or fewer than before and none new. JOBS=2 files at a time."""
import concurrent.futures as cf, os, re, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objrel, ver, vc5
from mcheck import load_manifest, sections, va_to_off
a = sys.argv[1:]; W = "-w" in a; a = [x for x in a if x != "-w"]; lo, hi, cond = 0, 40, "U9_JP"
while a and a[0] in ("-n", "-c"):
    if a[0] == "-n": lo, _, hi = a[1].partition("-"); lo, hi = int(lo), int(hi or lo)
    else: cond = a[1]
    a = a[2:]
D = open(ver.ORIG, "rb").read(); S = sections(ver.ORIG); F = {}
for r in load_manifest(ver.MANIFEST):
    if r["kind"] == "func" and r["size"]: F.setdefault(r["cand"], (r["va"], r["size"]))
def functions(obj):
    _, secs, defs = objrel._load(obj); out = {}
    for s, (n, v) in defs.items():
        k = s if s in F else s[1:] if s[:1] == "_" and s[1:] in F else None
        if k and n > 0: out[k] = (secs[n - 1], v)
    return out
def openf(obj):
    """functions of the object that differ: name -> number of bytes"""
    R = {}
    for k, (sec, v) in functions(obj).items():
        va, n = F[k]; o = va_to_off(S, va); x, y = bytearray(sec[0][v:v + n]), bytearray(D[o:o + n])
        if len(x) < n: x += b"\xfe" * (n - len(x))
        for rel in sec[1]:
            p = rel[0] - v
            if 0 <= p < n: x[p:p + 4] = y[p:p + 4] = b"\0" * 4
        c = sum(p != q for p, q in zip(x, y))
        if c: R[k] = c
    return R
def block(n): return f"#ifdef {cond}   // symbol-number padding\ntypedef int " + ",".join(f"zjp{i}" for i in range(n)) + ";\n#endif\n" if n else ""
def one(spec):
    src, _, at = spec.partition("@"); t = open(src, encoding="latin1", newline="").read(); nl = "\r\n" if "\r\n" in t else "\n"; best = []
    with tempfile.TemporaryDirectory(dir=os.path.relpath(ver.build())) as tmp:
        tmp = os.path.relpath(tmp)                                          # a path that begins with / is an option for CL
        def comp(text, n):
            f = f"{tmp}/p{n}.cpp"; open(f, "w", encoding="latin1", newline="").write(text); ob = f[:-3] + "obj"
            q = vc5.run(["wine", vc5.CL, "/c", "/nologo"] + vc5.BASE_FLAGS + ver.DEFS + vc5._marker_flags(src) + ["/Iinclude", "/I" + os.path.dirname(src), f, "/Fo" + ob])
            return None if q.returncode else openf(ob)
        if at:
            m = re.search(r"^// (\w+) [^\n]*$(?=)", "", re.M); name = next(k for k, (va, n) in F.items() if va == int(at, 16)); short = re.match(r"\?*(\w+)@", name); short = short[1] if short else name
            p = [m.start() for m in re.finditer(r"^[^\s/#}][^;\n]*\b" + re.escape(short) + r"\s*\([^;]*?$", t, re.M)]
            if not p: return spec, "function not found in the text", None
            pos = p[-1]
        else: pos = re.search(r"^#include", t, re.M).start()
        put = lambda n: t[:pos] + block(n).replace("\n", nl) + t[pos:]
        base = comp(t, 9999)
        if base is None: return spec, "does not compile", None
        for n in range(max(lo, 1), hi + 1):
            r = comp(put(n), n)
            if r is not None: best.append((len(r), sum(r.values()), n, r))
            if r == {} and not os.environ.get("ALL"): break
    best.sort(key=lambda x: x[:3]); msg = f"without {len(base)} open {sorted(base.values())}; " + ", ".join(f"{n}: {c} open ({b} B)" for c, b, n, _ in best[:5])
    if best and W and (best[0][0] == 0 and base or best[0][0] < len(base) and set(best[0][3]) <= set(base)):
        open(src, "w", encoding="latin1", newline="").write(put(best[0][2])); msg += f"  -> written {best[0][2]}"
    return spec, msg, best
if __name__ == "__main__":
    vc5.ensure_wineserver()
    with cf.ThreadPoolExecutor(int(os.environ.get("JOBS", 2))) as ex:
        for s, m, b in ex.map(one, a): print(s, m, *(f"\n     open: {k} {v}" for k, v in (b[0][3].items() if b and b[0][0] else ())), flush=True)
