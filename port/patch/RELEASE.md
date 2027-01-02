# Ultima IX: Ascension, the clang build

A new build of the game's program from the decompiled source, with a menu for corrected faults, keys, cheats, settings and resolution (Ctrl+F11), support for mods, and a loader that runs the game on Linux without Wine.

**You need your own copy of the game.** The patch takes two programs, unchanged, and refuses every other `u9.exe`:

* the one GOG sells;
* the unofficial version 1.19f. If you have the CD, install the unofficial patch 1.19f first. The official versions up to 1.18f cannot be patched directly, because their program is encrypted. We tried 1.19f with GOG's files only, not with an installation from the CD.

These packages contain no file of the game. The patch holds only what differs.

**The Windows version is a beta.** It was tested in Wine, and briefly on real Windows (Windows 11, GeForce GTX 970, the version from GOG): it installs, starts and plays there, but nobody has played it for hours yet. The Linux version was tested on Linux. Reports are welcome, also "it works": https://github.com/KarlClinckspoor/u9_decomp/issues. Keep a copy of your saved games.

## Linux

Needed: the 32-bit versions of SDL2 and OpenGL (Debian, Ubuntu: `sudo dpkg --add-architecture i386`, `sudo apt update`, `sudo apt install libsdl2-2.0-0:i386 libgl1:i386`).

1. Unpack into the folder of the game, beside `u9.exe`.
2. Start `./u9linux u9_clang.patch` there. The change is made in memory; no file of the game is written.

`./u9linux u9.exe` runs the original program.

## Windows (beta)

1. In the folder of the game, keep the old `glide2x.dll` under another name.
2. Unpack into that folder.
3. Start `u9patch.exe`. It writes `u9_clang.exe` beside your `u9.exe`, which stays as it is. If you would rather read a program before you run it: `python u9patch.py` does the same.
4. In `Options.ini`, set `Game Rasterizer=3`. Without this the game runs, but there is no menu on Ctrl+F11.
5. Start `u9_clang.exe`.

The programs are not signed, so Windows may warn about them. Compare the checksums in `SHA256SUMS`.

## What is new

* **Corrected faults**, each with its own switch: crashes and lost saved games (on), what was clearly not intended (off), what changes the difficulty (off).
* **Resolution** (menu, page Settings): *Render scale* makes the picture sharper while the game runs; *Game resolution* works from the next start on, and the menu says so. The game knows no widescreen sizes, so a wide screen shows black bars at the sides.
* **Sound:** it stops while the menu is open.
* **New Game** in the journal really begins anew.
* **Mods:** tables, texts and conversations as text files, made with `u9mods`. `examples/football` adds a football pitch in the west of Britannia: copy that folder to `mods/football` in the folder of the game. `examples/flintlock` gives the Avatar a musket and a shooting range (copy it to `mods/flintlock`). Both save into folders of their own.

## Known limits

**Saved games.** Keep several saved games, including an older one from a quiet moment. The original game has these faults too, and this version does not correct them:

* **Near a moving ship** (Raven's ship, perhaps pirate ships too): do not save. After loading, the game may treat you as the helmsman, and you can no longer walk. If this happens, load an older saved game.
* **During the voyage with Raven:** do not load a saved game. The game may crash at the next change of map. If you need to load one, quit the game and start it again first.
* **Caught in a spider's web:** do not save until you can move again. After loading, you may stay stuck. If this happens, load an older saved game.
* **While the Wizard Eye spell is active:** do not save. A game saved then crashes when you load it. The journal does not open during the spell, and we do not know whether there is another way to save.

We saw the first three faults only in situations we set up by hand. We do not know how often they happen in normal play, or whether the game lets you save or load at those moments at all.

**Other limits**

* The game has only 4:3 and 5:4 screen sizes. A wide screen shows black bars at the sides.
* If you close the window while a summoned demon is present, the game crashes, as the original does. Nothing is lost.
* We have not tested an installation from the CD, or U9GL together with this build.

## Remove it

Delete the files of the package and `u9_clang.exe`, `fixes.txt` and `custom.kmp`; give the old `glide2x.dll` its name back. In `Options.ini` the menu changes single lines.
