# Modern compiler, Linux, OpenGL, changeable tables

Where the work stands: [STATE.md](STATE.md).

**The rule: every change to the source keeps the bytes of the VC5 build.** `tools/build.py` must say 10147 passed, 0 failed. Lines that only a modern compiler may see stand in `#ifdef U9_MODERN`.

| Folder, file | What |
|---|---|
| `build.py`, `link.py`, `u9clang.py` | the clang build: clang's code beside the original `u9.exe` |
| `linux/` | loader that runs `u9.exe` or the clang build on Linux without Wine |
| `glide/` | OpenGL renderer behind the functions of Glide 3Dfx 2.x; on Windows a `glide2x.dll` |
| `mods/` | tables, texts and conversations from text files. [Guide for makers of mods](mods/README.md) |
| `emu.py`, `abicheck.py`, `abiuse.py`, `argcheck.py`, `stackcheck.py`, `virtcheck.py`, `regcheck.py` | search for differences between clang's code and the original |
| `out/` | everything built. Ignored by git; the clang build and extracted texts are content of the game and belong in no repository |

## Building

    make -C port                          # u9linux, u9mods, glide2x.dll, u9mods.exe into port/out/bin
    python port/build.py -j 3             # clang objects (only what changed)
    python port/u9clang.py                 # port/out/u9_clang.exe
    port/out/bin/linux/u9linux u9.exe     # in the folder of the game

Needed: clang 21, gcc with 32-bit support, mingw-w64, 32-bit SDL2.

## Which functions the tests use

`cover.py` keeps a tally of the game's functions that our tests enter: `sim/coverage.tsv` (every function with the parts that use it) and `sim/COVERAGE.md` (areas, classes never used, functions next to used ones). `alltests.sh` adds to it at every run. For a new test: `cover.py next`, `cover.py show AI_Dragon`, then `cover.py run PART` or `cover.py add PART DIR`. Entered does not mean that the result was checked.

## The patch for players

`u9_clang.exe` contains the game, so only the difference to the player's own `u9.exe` can be passed on:

    python port/patch/make_patch.py GOG/u9.exe port/out/u9_clang.exe u9_clang.patch 1.19f/u9.exe

| System | How the player uses it |
|---|---|
| Windows | `u9patch.exe` and `u9_clang.patch` into the folder of the game, double click: writes `u9_clang.exe`. `/quiet`: no windows, exit code 0 = done |
| Linux | `./u9linux u9_clang.patch` in the folder of the game: changes are made in memory, no file is written |
| both | `python3 u9patch.py`: the same as the Windows program, short enough to read first |

Only for the unchanged `u9.exe` of GOG or of the unofficial patch 1.19f (SHA-256 in the patch); everything else is refused. The code is `patch/apply.h`, used by the first two. Result identical by all three ways, wrong and damaged files refused; `u9patch.exe` in Wine and on Windows 11.

## The clang build

Called "hybrid" until 2026-12-27 (`u9_hybrid.exe`, `hybrid.py`); older commits and notes use that name.

9,566 of 10,034 functions are new; the first 5 bytes of the old one lead to the new one. The rest stays original: 442 under 5 bytes, 19 in assembly, 7 that GOG changed. `--only` and `--skip` switch functions, to narrow down a fault.

What went wrong with clang and is repaired:

| Fault | Search | Repair |
|---|---|---|
| Caller uses a result that the function does not declare | `abicheck.py`, `abiuse.py` | 28 functions return `int` under `U9_MODERN` |
| Virtual function returns `bool` or `char`, caller reads an `int` (`IsOnMap`: every change of map ended the particle effects) | the end of the story, tried | `build.py` lets every such result fill the register |
| Caller passes a `short` in a register, the function reads an `int` | `argcheck.py` | `FadeOutItem_Start` cuts it itself |
| An argument of the outer of two nested calls given to the inner one: the old compiler pushes the same bytes, clang does not. about 80 calls in 45 files (sea and river sounds missing, explosions, weapon trails, sitting, sleeping, Freeze, two journal entries) | `stackcheck.py`, `virtcheck.py` | corrected in the source; it still matches byte for byte |
| A function called without the register it needs (`RestoreIdleAnimation()` without the activity): in VC5's code the value was still there. Six activities; hammering at an anvil crashed | `regcheck.py` | corrected in the source; it still matches |
| `fabs` declared with `float`: VC5 makes an instruction of it, clang a call that reads 8 bytes. The camera did not circle the Avatar at Full Heal, Invisibility, Time Stop, Create Reagents and Infernal Armor | `spelltest.sh` | the one place, by compiler |
| The original reads variables that it never sets; stack addresses lie there. As a `float` such an address is practically 0 on Windows, but not on Linux | the camera of the same spells, now in the original under `u9linux` | the loader puts the stack below the program, as Windows does |
| `delete[]` on objects with a virtual destructor goes through their table in VC5 | crash on closing | written out in three places |
| Variables that not every path sets | emulator | compiler option: they start as 0 |
| Closing during a conversation (fault of the original too) | play test | a fix with a switch, see below |

`emu.py` runs each function in both versions on random input. Result for 10,029 functions: 6,204 equal, 1,459 (STUB) differ only when calls are replaced by placeholders, 700 (REAL) differ, 1,666 could not be tested. The REAL ones were sorted into groups and samples of each group were read, not every one: calls that clang puts inline, rubbish in unused halves of registers, table pointers of objects that are just being destroyed, last bits of floating point numbers. No open fault is known, but this is no proof.

## Corrected faults

The clang build can correct faults of the original, each with its own switch. In the source:

    #ifdef U9_MODERN
        if (FIXED(FIX_NAME)) { corrected } else
    #endif
        { original }

VC5 never sees these lines, so the exact build stays exact. `fixes.h` holds the list: name, group, number in the code review, description. The program reads `fixes.txt` in the folder of the game when it starts (`u9mods fixes` lists the switches and writes the file) and writes `fixes_log.txt`. No file: the group `protect` is on, the others off. `all = off` is the original game.

| Group | Meaning | Without a file |
|---|---|---|
| `protect` | crashes and lost saved games | on |
| `repair` | clearly not intended | off |
| `balance` | makes the game easier or harder | off |

**The menu:** Ctrl+F11 in the running game opens a window with these switches, on Linux and on Windows. It needs the OpenGL renderer from here (`glide/`), not another `glide2x.dll`. The game stands still while it is open. Mouse or keyboard (arrows, space); Escape or Ctrl+F11 closes. A change works at once and is written to `fixes.txt`; lines of your own stay. Exceptions: `intelligence` works from the next load on. With the plain `u9.exe` the menu only says that it does not work there. Pages: *Crash fixes* (`protect`), *Bug fixes* (`repair`), *Balance*; the names in `fixes.txt` are the old ones.
Its code is `glide/overlay.cpp`; the renderer runs it inside `grBufferSwap` and finds the switches of the clang build by a mark in memory (`u9_fix_link` in `fixes.h`). The window is drawn with [Dear ImGui](https://github.com/ocornut/imgui) 1.91.9b, MIT licence, in `imgui/` (unchanged, without the demo). Its letters are Inter, SIL Open Font License (`glide/menufont.inc`, `glide/Inter-OFL.txt`), 1/46 of the height of the screen and at least 13 points. All sound stops while it is open, because the game does not refill its sounds and they would repeat: on Linux the output stands still (`sound_pause`), on Windows `SoundManager::SetPaused` (5350C0) does it.

**Keys, cheats, settings** (2026-12-26): three more pages of the same menu, code in `glide/settings.cpp`, the same for both systems. It works on the game's own list of commands (84F80C) and table of options (78B538) at their fixed addresses, only in the clang build; with the plain `u9.exe` the pages are not there.

* *Keys*: every command that does something. A key that another command has is taken from it after a question. Written to `custom.kmp`; `Current_Keymap` in `Options.ini` then names this file, `Default.kmp` stays as it is, and "Reset to defaults" goes back to it. Commands without a key get the line `undefined = NAME`, or some would get their first key back. Not possible: Escape, F1 to F12, PrintScrn, and the plain `;` (starts a comment).
* *Cheats*: the commands of the makers. `set_do` only notes them; `set_step` calls them from the message loop after the menu is closed, under the conditions of `WorldGump::OnKey`. By key they are done without a question.
* *Settings*: 26 of the 102 options. A setting works at once only where the game reads the number each time, or where `apply` hands it on as the game's own page of options does. One line of `Options.ini` is replaced, all others stay byte for byte (Wine's own function takes out the empty lines). A new one: one line in `set_opts`, and `apply` if the game has copied the number.
* *Spicy* ("Spicy commands"): test functions of the makers that are complete in the program but had no name in the list (`set_spice` in `settings.cpp`; `UNUSED.md` of the documentation repository). `add_spice` enters them with `AddCommand`, only in the clang build; after that they are commands like all others, also for keys. The game keeps a name from `custom.kmp` that it does not know, with its key and without a function, so the plain `u9.exe` does nothing at such a key. Spells: 21 are cast at once by `KeyCommand_CastSpell`; the 17 that need a target only fizzle there and go through `AI_Avatar::SelectSpell` (417720), as from the book. Left out because nothing was to be seen: push and toss, drawing mode (gray picture), test of the fog, hiding of rooms, places of blows, sight of people; the rituals, which `CastSpell` does not know.
* *Settings, Resolution* (2026-12-28): *Render scale* draws 1 to 4 times the points of the game's own size and changes at once (`glide_scale` in `glide/u9glide.c`; `PictureScale` in `Options.ini`, `[Video]`). *Game resolution* writes `GameScreenWidth` and `GameScreenHeight`; the game reads them once, at the start, because books and buttons are laid out for that size. A window says so when another size is chosen, and a yellow line stays until the restart; it stays also for the other settings that need one. Only the sizes that the game knows for Glide, all narrow (4:3 or 5:4): on a wide screen there are bars at the sides.
* Not offered: options without effect, `Game Rasterizer` (the menu exists only with Glide).
* The plain `u9.exe` reads the same two files at its next start.

Test: `settingstest.py` (15 seconds, no window; without a picture the crosshair hits nothing, so a place chosen there is the corner of the map, and summoning crashes: only in the test), part `menu` of `alltests.sh`.

A new fix: one line in `fixes.h`, the condition in the source, a case in `fixtest.sh`. That script runs every fix once off (the fault must show) and once on (it must be gone). A new virtual function does not work: the clang build keeps the tables of the original. The plain `u9.exe` is not changed by any of this.

`simtest.sh` and `simcmp.py` run a scene repeatably and fast, without a window, and compare two runs (`linux/sim.c`). On top of it, original against the clang build:

| Script | What | Time |
|---|---|---|
| `worldsaves.sh`, once | makes saved games at 44 places of 25 maps, the Avatar invulnerable | 1 min |
| `worldtest.sh` | two minutes at each place; events (creatures, fights, hits, effects, sounds, music, weather, jumps) compared; `simspread.py` against the original with other rounding | 7 min |
| `daytest.sh` | ten minutes untouched, and a whole day in ten minutes: hour, light, weather | 4 min |
| `questtest.sh` | the end of the story: eight shrines, glyphs out of the columns, relics at the barrier, runes to Raven and Lord British, 20 talks of the main story (`talk_NAME`), pillars, both endings; `questtest.sh ways`: 79 changes of map (`quest/ENDGAME.md`) | 7 min, 20 min |
| `quest/talktest.sh [NAME..]` | every step of the conversations of Raven, Lord British, Aidon, Batista, Katrina, Eustus and Shamino, entered directly with none and with all of the flags it asks; original against the clang build; an hour or more for all |
| `quest/play.py run o\|h`, `compare` | the whole story in 88 stages, from Earth to the good ending; what is set by hand: `play.py list` | not measured |
| `quest/lxplay.py STAGE..` | the same stages with window, OpenGL and movies, on the clock of the computer | 1 h with 2 at once |
| `quest/falltest.sh NAME MS` | do relic and rune of a cleansed shrine fall down at this length of a picture ("shrine fix") | 1 min |
| `savetest.sh` | the saved game of each place, value by value | 4 min |
| `SIM=1 fixtest.sh` | every fix off, on, and in the original | 2 min |
| `spelltest.sh` | binding ritual at a real circle (also with wrong words), then the new spell cast; 38 spells, each alone from a save with all spells; all in a row | 3 min, with other rounding 10 |
| `WAYS="save hop spam" spelltest.sh` | every spell saved by a direct call while it runs and loaded again, over a change of map, 12 times in a row | 7 min, with other rounding 30 |
| `thingtest.py` | the event handler of every kind of thing once (use, drop, touch, appear ..), fire missiles, all commands a key can have | 15 min with other rounding |

In `spellways` the original and a build with the corrections off end when a save of the spells 11, 14, 29 or 45 made by a direct call is loaded, and with Inferno (35) 12 times in a row (UR-162). Only the save of 45 can also be made in the journal (UR-169); the white potion, spell 11 as a thing, is the other one (UR-168, `uitest.py keep_white_30`). A save made during Armageddon has to be loaded in a fresh program: the film ends the game first.

**All of them after a change of the source, the loader or a mod: `port/alltests.sh`** (parts: `check menu ui world day save fixes spells spellways things`). Another program: `X=FILE.exe port/alltests.sh`; with a folder of mods: `MODS=FOLDER`. Each script takes `X=` too. Results in `~/.cache/u9run/all/NAME`. What a mod changes on purpose is reported as a difference.

`emu.py` compares with the original: differences in functions that use `FIXED` are expected.

## Testing by script

`U9_TEST=FILE u9linux …`: each line `SECONDS ADDRESS [ecx=V] [edx=V] arguments…` calls a function of the running game. Values: numbers, `*ADDR`, `&ADDR+OFF`, `$` (last result), `"text"`, `(floats)`, `[ints]`; also `poke` and `show`.
Other variables: `U9_WINDOW` (window instead of the full screen), `U9_MOUSE=1.5` (mouse faster by this factor; `desktop`: the pointer of the desktop, as before 2026-12-25), `U9_LOG`, `U9_TRACE`, `U9_CORE`, `U9GLIDE_SCALE=1..4` (finer picture), `U9GLIDE_LOG`.

## Rules for the renderer

It was written from the public Glide 2.x documentation and from what the game calls. Nobody who works on it may read the code of U9GL.

## Open

A real graphics card and real sound; saving through the journal with the mouse; hours of play; gcc (59 files); one header per class.
