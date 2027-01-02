# A flintlock for the Avatar, and a shooting range

An example of a mod that is a program: a musket that is aimed, fired and loaded, and a range in the west of Britannia that says how good each shot was.
The game's files and `u9.exe` stay as they are. Only the Avatar has a musket.

## Install
1. Copy this folder to `mods/flintlock` in the folder of the game (so that `mods/flintlock/flintlock/range.txt` exists).
2. Start the game as in [../../README.md](../../README.md): with `u9linux` on Linux, with our `glide2x.dll` and the Glide renderer on Windows (the mod was tested in Wine only).

## Play
| | |
|---|---|
| **Insert** | to the shooting line; once more: back to where you were |
| **Home** | the musket from the back into the hands, or back again |
| **Click** | fire at what the crosshair is on. A weapon of the game is put away when the musket is taken in hand |

After a shot the Avatar loads by himself, five seconds. Who walks or has just taken the musket up shoots badly; wait a second, then the aim is steady.

## The range
Three targets with ten rings, 7, 14 and 24 metres away. Only shots from the line count. The board beside the line shows the holes large, all three targets in one, the last one in yellow, with
- the ring that was hit, 10 is the middle, 0 a miss,
- how far beside the middle the ball struck, in centimetres left or right, high or low,
- the total, and after ten shots the mean distance, your best series and a rank, from THE TARGETS ARE SAFE to MASTER MARKSMAN.

The next shot begins a new series. The camp behind is inhabited. Somebody who walks into the line of fire is not wounded and the shot is not counted (`safe = 0` changes that). Everywhere else the ball wounds: 60 to 90 points, armour or not (it is reported to the game like an arrow), and people take it as an attack.

## Saved games and the first start
The mod has saved games of its own, in `savegame_flintlock` beside `savegame`; yours are neither read nor changed. The first time you stand at the range at once, dressed, at ten in the morning. To take the musket into a game of yours, copy its `u9gameN.sav` from `savegame` to `savegame_flintlock` and load it with the journal.

## Good to know
- **Before you take the mod away, press Insert to go back, and save.** The ground of the range is level in memory only; without the mod the old ground is there again.
- Nothing of the mod is written into saved games. After loading, the musket is on the back and loaded, and the board is empty.
- There is no ammunition to carry, and the musket cannot be bought, dropped or lost.
- With the football mod at the same time: the range is beside the pitch, and the bank of the one runs into the other.
- Everything that can be set is in `flintlock/range.txt`.

## How it is made
`../../flintlock.c` (musket, ball, judging), `../../flintlock_draw.h` (drawing) and `../../scene.h`, which it shares with the football mod. No model, picture or sound file is used: the musket is made of numbers, and so is the bang. The poses are pictures of the game's own animations for bow and staff, held still.

| Function of the game | What for |
|---|---|
| `Map::Load` 4DF8D0 | level the ground |
| `Camera::UpdateWeaponEffects` 55FAE0 | flight of the ball, poses and drawing, once a picture |
| `WorldGump::OnMouse` 498780 | the trigger |
| `WorldGump::OnKey` 49A6A0 | the two keys |

The ball flies in steps of 4 ms, each tested with the game's own `CollisionBody::CastSphere`. A hit is reported with `NpcManager::ApplyEnvironmentDamage`, as for an arrow.
