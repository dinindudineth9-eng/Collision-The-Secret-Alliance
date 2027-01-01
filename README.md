# Collision — The Secret Alliance (first playable 0.1)

A short, first-person 3D game section for **Windows x64**, built with C++17 and raylib 5.5.
It adapts the underground archive part of Mission 05 from the supplied script: play the
Cairo archive with Nila and Zayn as they solve the light puzzle, recover the data and
escape to the uplink.

## Play

1. Download or clone this repository, keeping the folder structure.
2. Double-click `Collision.exe` (keep `data/` next to it).

No editor, installation or network is required. Windows x64 with an OpenGL 3.3 graphics driver,
1280 x 720 window, mouse and keyboard. This is an unsigned development build.

**Controls:** `L` selects English or Sinhala dialogue and subtitles before starting; `Enter`
starts or resumes; `Esc` pauses; `Q` exits from a menu; `M` returns to the title from pause;
`WASD` moves, mouse looks, left `Shift` sprints, `Space` jumps, `Tab` switches heroes, `E` interacts.

See `Start Here.txt` for the full walkthrough notes and scope.

## Contents

- `Collision.exe` — the playable Windows build
- `Start Here.txt` — how to play, scope and rebuild notes
- `data/` — textures, fonts, sound effects, and the English and Sinhala voice and subtitle files
- `source/` — `game.cpp`, `audio.py`, and the font and raylib license notices

## Scope

A short first-person adaptation of the underground part of Mission 05, not the entire
12-minute mission or the eight-mission campaign. No exterior districts, character models,
cinematics or combat. Five dialogue pairs use event cues rather than the full mission clock.
Temporary synthetic voices (eSpeak NG), not actor recordings. Tested via Wine, not on native
Windows hardware.

## Rebuild (optional)

C++17, MinGW-w64 x64 and raylib 5.5 win64 MinGW static release. From the repository root,
replace `RAY` with the path to the extracted raylib folder:

```
g++ -std=c++17 -O2 -static -s -mwindows source/game.cpp -IRAY/include -LRAY/lib -lraylib -lopengl32 -lgdi32 -lwinmm -o Collision.exe
```

## Credits

Textures: Poly Haven (CC0) — `sandstone_blocks_05`, `monastery_stone_floor`, `old_sandstone_02`.
Font and raylib notices are in `source/`. Dialogue adapted from the supplied fan script.
