
# 99Things! — MiyooCFW
A native MiyooCFW handheld remix of the original DOS puzzle game **99Things!** ([4am.org/99](https://4am.org/99)).

Find matching things hidden across colourful puzzle boards, with five artwork packs, music, sound effects, timed challenges and persistent records.

## Screenshots

<img width="320" height="240" alt="Main Menu" src="https://github.com/user-attachments/assets/5ef0c2ea-a6f0-4ac1-aebe-c89157152101" />
<img width="320" height="240" alt="7x7 Quick Game" src="https://github.com/user-attachments/assets/97737442-42ad-4d02-b2e7-6bfef83543b2" />
<img width="320" height="240" alt="ALT artwork" src="https://github.com/user-attachments/assets/c84bce29-809c-4004-ac7c-924fd9623848" />
<img width="320" height="240" alt="99 Things mode" src="https://github.com/user-attachments/assets/60dbe44e-3447-4bae-8e44-39f82c5db6fe" />


## Video Capture
https://github.com/user-attachments/assets/358e6ba3-8f2b-4d5a-859f-1889fe952979


## Download and installation

The standalone game distribution contains **99things.gpe** and a player README. Extract the executable to a game folder on your SD card and launch it using GMenu2X. All artwork and music are embedded in the executable.

**Tested:** Powkiddy Q90 running MiyooCFW. **Expected but not hardware-tested:** Powkiddy V90, Q20 Mini, PocketGo V1 and compatible BittBoy handhelds with MiyooCFW.

Keep **GAME.DAT** alongside the game to retain settings and records, and back it up before replacing the executable.

The attempted IPK installer was not working reliably and is **not** part of the v1.0 release.

## How to play

Find every instance of the target shown in the side panel. Complete all target categories to clear a puzzle.

- **D-pad:** move the cursor and navigate menus.
- **A:** select / find a thing.
- **Shoulder buttons:** switch boards in multi-board games.
- **START:** pause / resume.
- **B:** return where offered.

## Features

- Quick Game: 4×4, 5×5, 6×6 or 7×7 boards.
- 99Things Game: one to four 11×9 boards.
- Custom Game with adjustable puzzle settings.
- Five difficulty levels and five artwork packs: **ORIGINAL**, **OG REMIX**, **ALTERNATIVE**, **EMOJI**, **ICONIC**.
- Timed or untimed gameplay, white or black side panel, separate music and effects volumes.
- Top-three local high scores on timed puzzles, initials and replayable puzzles.

Visit **About** by selecting the 4am logo using RIGHT from the main menu.

## Source and licensing

The project's original source code is released under the **MIT licence**. Third-party artwork and music retain their respective terms; see [CREDITS.md](CREDITS.md) and the licence notices in the source distribution. Brand logos are trademarks of their owners; inclusion does not imply endorsement.

The project is a fun remix, not intended as a commercial release. This describes its purpose and **does not** add a restriction to the MIT licence.

The project was created using ChatGPT, based on the original DOS game. The finished source package contains an ARMv5TE build script and supporting art/music assets.

**Original game:** https://4am.org/99

## Build

The supplied complete source distribution includes `build.sh` for Clang/LLD targeting ARMv5TE Linux:

```sh
sh build.sh
```

Build inputs must be present; the game is not built by the repository documentation alone.
