# Ultima IX: Ascension, decompiled

*Ultima IX: Ascension* (Origin Systems, 1999) as C++ source. The original compiler, Microsoft Visual C++ 5, turns it into the same machine code as the game's `u9.exe`, in the versions 1.03, 1.05, 1.07, 1.18 and 1.19f and in the Japanese one. A modern compiler makes a new build from it, with corrected faults, a menu in the game, mods, and Linux without Wine.

**You need your own copy of the game.** This repository holds no files of the game, no compiler and no finished `u9.exe`.

![The menu in the game](images/menu-crash-fixes.jpg)

## Play it

[Download](https://github.com/KarlClinckspoor/u9_decomp/releases/latest) a package, unpack it into the folder of the game and follow its `README.md` ([the same text here](port/patch/RELEASE.md)).

| System | State |
|---|---|
| Linux | tested. Needs the 32-bit SDL2 and OpenGL, no Wine |
| Windows | **beta**: tested in Wine, and briefly on real Windows (Windows 11, GeForce GTX 970, the version from GOG) |

The patch takes the `u9.exe` that GOG sells or the one of the unofficial patch 1.19f, unchanged. The official versions up to 1.18f are encrypted; owners of the CD install 1.19f first. Your `u9.exe` is not changed.

Something does not work? [Tell us](https://github.com/KarlClinckspoor/u9_decomp/issues/new/choose). Please do not attach files of the game.

## The menu

**Ctrl+F11** opens it; the game stands still meanwhile.

| Page | |
|---|---|
| Crash fixes, Bug fixes, Balance | the corrected faults below, each with its own switch |
| Keys | other keys for every command |
| Cheats, Spicy | commands and test functions that the developers left in the program |
| Settings | resolution, sharper picture, view distance, sound and more |

| | |
|---|---|
| ![Bug fixes](images/menu-bug-fixes.jpg) | ![Settings](images/menu-settings.jpg) |
| ![Keys](images/menu-keys.jpg) | ![Cheats](images/menu-cheats.jpg) |

## Corrected faults

The matched source keeps every fault of the original. Only the new build can correct them. The links lead to the description of each fault in the [code review](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md), which also lists those that are still there.

**Crashes and lost saved games** (on unless you switch them off)

| Switch | What it does | Details |
|---|---|---|
| Silver serpent venom | Fixes a crash when you load a game while silver serpent venom is active, or one saved while it was active | [UR-001](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-001) |
| Locked target | Fixes a crash when you load a game while a target is locked | [UR-002](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-002) |
| Saving while poisoned | A game saved while you are poisoned loads correctly, including the green edge of the screen | [UR-003](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-003) |
| Write-protected files | You can save even if the game files are write-protected. If saving fails, the game tells you and keeps the older save | [UR-017](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-017), [UR-181](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-181) |
| Quitting in a conversation | Fixes a crash when you quit during a conversation | [UR-157](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-157) |
| Fading objects | Fixes a crash when you leave a map while an object is fading out with a sound | [UR-161](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-161) |
| Spell helpers | Fixes a possible crash when you cast a spell while Ring of Fire, Gust or Infernal Armor is active | [UR-162](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-162) |
| Saving during a camera flight | Fixes a crash and a missing interface after loading a game saved while the camera was flying by itself | [UR-163](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-163) |
| New Game on Earth | New Game restarts the program and really starts over. Originally, if you were on Earth, the house stayed as you left it, without clothes and journal | [UR-165](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-165) |
| Characters leaving the area | Fixes a crash when a character leaves the area while turning | [UR-166](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-166) |
| Attacks during a map change | Fixes a crash when a character attacks during a map change | [UR-167](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-167) |
| Saving after a white potion | Fixes a crash when you load a game saved within about 2 seconds of drinking a white potion (Infernal Armor) | [UR-168](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-168) |
| Saving during Armageddon | Fixes a crash when you load a game saved while Armageddon was being cast. The spell is over then | [UR-169](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-169) |
| Saving just before a blow lands | Fixes a crash when you load a game saved just before a blow, bite or arrow hits | [UR-170](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-170) |
| Saving while a wardrobe opens | Fixes a crash when you load a game saved while the doors of a wardrobe were moving | [UR-171](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-171) |
| Saving during Time Stop | You can no longer save during Time Stop by choosing another spell first. A game saved that way loads without the spell | [UR-172](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-172) |
| Saving while seated | Saving while you sit, lie or walk to a chair no longer leaves you unable to climb steps. You stand up when you save or load. Also mends older saves | [UR-173](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-173) |
| Saving after a purple potion | You no longer stay invulnerable for good after saving within 5 seconds of drinking a purple potion. Also mends older saves | [UR-174](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-174) |
| Invisibility | Invisibility ends as it should after a map change or after loading | [UR-175](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-175) |
| Locked target and map change | Fixes a crash when you change the map while a target is locked | [UR-176](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-176) |
| Two Light spells | Fixes a crash when you change the map while two Light spells are active, one from a scroll | [UR-177](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-177) |
| Infernal Armor twice | Fixes a crash when Infernal Armor ends after you cast it while a white potion was working | [UR-178](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-178) |
| Chest of the Troll | Fixes a crash when you change armor or the map after loading, if you wore the Chest of the Troll before | [UR-179](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-179) |
| Loading while in bed | The game no longer runs 200 times too fast after you load while lying in bed | [UR-180](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-180) |

**Clearly not intended** (off unless you switch them on)

| Switch | What it does | Details |
|---|---|---|
| Mage Shield | The Mage Shield reduces fire, cold, lightning and other magic damage as soon as you equip it | [UR-005](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-005) |
| Magic protection after loading | Magic protection from Intelligence and an equipped Mage Shield still works after loading. Applies after the next load | [UR-006](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-006) |
| Next target key | The key cycles through all visible enemies instead of ending the lock | [UR-007](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-007) |
| Invulnerability potion | A second potion extends the effect instead of ending it | [UR-012](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-012) |
| Kimberly's reward | Kimberly gives you the two vials of Serpentwyne she promised once the Serpent is free | [UR-015](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-015) |
| Falling objects | Objects fall at any frame rate. The rune and relic of a cleansed shrine no longer hang in the sky | [UR-160](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-160) |

**Changes how hard the game is** (off unless you switch them on)

| Switch | What it does | Details |
|---|---|---|
| Shield blocking | A raised shield blocks attacks from the front, for you and for enemies. Originally it hardly ever did. Flinching and stuck arrows also follow the side of the hit | [UR-004](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-004) |
| Drowning | Without air you lose hit points ten times a second instead of every frame | [UR-008](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-008) |
| Ice hound | It waits 200 seconds between Freeze spells, as its data says, instead of casting again after its next bite | [UR-009](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/CODE_REVIEW.md#ur-009) |

## Mods

Tables, texts and whole conversations can be changed with text files: [how to](port/mods/README.md). Mods save into folders of their own. Two examples show that a mod can also be a program:

| [Football in Britannia](port/mods/examples/football/README.md) | [A flintlock and a shooting range](port/mods/examples/flintlock/README.md) |
|---|---|
| ![Football](images/football.jpg) | ![Flintlock](images/flintlock.jpg) |

## What is in this repository

| Folder | What |
|---|---|
| `src/`, `include/` | the program, by subsystem. A number in a name is the address in 1.19f |
| `stubs/` | placeholders that the linker needs for names defined elsewhere. Not part of the program |
| `config/` | symbols, addresses and sizes for each version; names and descriptions |
| `tools/` | build with Visual C++ 5, comparison byte by byte, behaviour tests, `public/repocheck.py` |
| `port/` | the build with clang, the Linux loader, the OpenGL renderer, corrected faults, menu, mods. Start with [port/README.md](port/README.md) |

How the work was done, how the game works and what we learned is in [u9_decomp_docs](https://github.com/KarlClinckspoor/u9_decomp_docs): [the story](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/STORY.md), [game mechanics](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/mechanics/README.md), [the versions](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/VERSIONS.md), [the port and its tests](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/LINUX_PORT.md), [lessons for other projects](https://github.com/KarlClinckspoor/u9_decomp_docs/blob/main/docs/LESSONS.md).

## The exact build

Needed: Linux with Wine, Python 3.12 with `capstone` and `unicorn`, Visual C++ 5.0 with Service Pack 3 in `toolchain/`, and the program of version 1.19f as `u9.exe` in this folder. Neither is included.

    make build            # version 1.19f: compile, link, compare every function
    make build V=107      # another version: 103 105 107 118 118jp (Japanese) 119

Every function gives the same bytes, in all versions.

## The clang build

Needed: clang, gcc with 32-bit support, mingw-w64, 32-bit SDL2, the `u9.exe` of version 1.19f in this folder as above, and the one that GOG sells as `game/u9.exe` (or `U9_GOG=FILE`).

    make -C port
    python port/build.py -j 4
    python port/u9clang.py        # port/out/u9_clang.exe

`u9_clang.exe` contains the game's own program: do not pass it on. The [patch](port/README.md#the-patch-for-players) holds only the difference.

Before you share anything, `tools/public/repocheck.py` compares a repository, its history or a release with your copies of the game and the compiler, and reports what must not get out. `--help` explains it.

## Thanks

* The people at Origin Systems who made the game, and those who brought out the unofficial patch 1.19f: this source stands on that version.
* [Dear ImGui](https://github.com/ocornut/imgui) by Omar Cornut (the menu), [pl_mpeg](https://github.com/phoboslab/pl_mpeg) by Dominic Szablewski (the movies), the font [Inter](https://rsms.me/inter/) by Rasmus Andersson, and [SDL](https://www.libsdl.org/).
* [Ghidra](https://ghidra-sre.org/), [Capstone](https://www.capstone-engine.org/) and [Unicorn](https://www.unicorn-engine.org/), the tools behind the matching.
* Most of the source was written by AI, Claude models of Anthropic, checked against the original bytes and directed by one person.

## Legal

A fan project, not affiliated with or endorsed by the owners of *Ultima*. Our own work is under the MIT licence; for the program itself we can grant no rights. See [LICENSE.md](LICENSE.md).
