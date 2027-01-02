# Football in Britannia

An example of a mod that is more than text: a football pitch with goals, nets, corner flags and a score board on the west side of Britannia, and a ball with physics of its own.
The game's files and `u9.exe` stay as they are.

## Install
1. Copy this folder to `mods/football` in the folder of the game (so that `mods/football/football/pitch.txt` exists).
2. Start the game as in [../../README.md](../../README.md): on Linux `./u9linux u9.exe`, on Windows with our `glide2x.dll` and the Glide renderer (the mod was tested in Wine only).

## Play
| | |
|---|---|
| **End** | to the pitch, in front of the ball; once more: back to where you were |
| **Click** | kick, in the direction in which you look. The ball must lie in front of the Avatar, within about his height |
| **Hold the button**, up to a second, and let go | a harder kick |
| Ball a little left or right of the middle of the view | the kick gets a spin and the ball a curve |
| With the free pointer | click on the ball itself. Beside its middle: curve; low on the ball: higher |
| **Walk into the ball** | dribble. Anybody else who runs into it pushes it too |

A goal counts on the score board, with a fanfare; after four seconds the ball lies in the middle again, also when it has been far outside for three seconds.

## Saved games and the first start
The mod has saved games of its own, in the folder `savegame_football` beside `savegame`; yours are neither read nor changed. The first time there are none: then you stand on the pitch at once, dressed, at ten in the morning, instead of waking up on Earth. End takes you to the bedroom, where the story begins.
To play football in a game of yours, copy its `u9gameN.sav` from `savegame` to `savegame_football` and load it with the journal.

## Good to know
- **Before you take the mod away, press End to go back, and save.** The ground under the pitch is made level, but only in memory. Without the mod the old hills are there again, up to 356 units (nearly three times the Avatar's height) above the pitch, and an Avatar saved on the pitch stands under them.
- Nothing of the mod is written into saved games: ball and score begin anew each time.
- Place, size, gravity, bounce, strength of the kick and the key are in `football/pitch.txt`. `gravity = 120` is the moon.
- The kick does no damage and does not anger anybody.

## How it is made
`../../football.c` (rules, physics) and `../../football_draw.h` (drawing), about 300 lines of C, linked into the loader. Four functions of the game are led through the mod with `mods_hook`:

| Function | What for |
|---|---|
| `Map::Load` 4DF8D0 | level the ground. The game reads the terrain straight out of its file, so the pages that change are made private first; the file is never written |
| `Camera::UpdateWeaponEffects` 55FAE0 | one step of the physics and the drawing, after the models, before the picture is shown |
| `WorldGump::OnMouse` 498780 | the click |
| `WorldGump::OnKey` 49A6A0 | the key |

Everything else is asked of the game itself: height of the ground, whether something stands in the way (a sphere sent along the path of the ball), where people are, the light of the hour, sounds, the kick of unarmed combat.
The physics: 240 steps a second; gravity, drag of the air, curve by spin, bounce, friction that turns sliding into rolling (hollow sphere), posts, crossbar and a soft net.

`U9_FOOTBALL=FILE` writes down where the ball is, every kick and every goal.
