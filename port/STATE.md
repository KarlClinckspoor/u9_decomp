# State of the port, 27 December 2026

Works, compared with the original program event by event: 44 places, a whole day, saved games, spells, the story from Earth to the good ending (by script). 17 faults of the original can be corrected by switches.

Real Windows: tried briefly (2027-01-02, Windows 11, GeForce GTX 970, the version from GOG). Not tried: many graphics cards, audible sound, hours of play by a person.
Known and not corrected: closing the window while a summoned demon is there crashes at exit, in the original too (UR-164 in the code review of the documentation repository).
The test scripts expect game folders in `~/.cache/u9run`; the top of each script says which.
