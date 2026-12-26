# Nakhla Football

An original football game with a late-90s feel, built from zero in C++ with AI, one video at a time.

![The game after video 1](docs/ep-01.png)

## Play

You need CMake and a C++ compiler. On a Mac: `brew install raylib cmake`. Elsewhere CMake downloads raylib itself.

    ./play.sh          # the newest version
    ./play.sh ep-01    # the version from video 1

On Windows: `cmake -S . -B build`, `cmake --build build --config Release`, then run `nakhla.exe` from the build folder.

| | Keyboard | Controller |
|---|---|---|
| Run | Arrows or WASD | Left stick or D-pad |
| Sprint | Shift or Space | R1 / R2 |
| Restart | R | |
| Full screen | F | |

Tested on a Mac so far. If you try Windows, Linux or a controller, open an issue and say how it went.

## Versions

| Tag | What it adds |
|---|---|
| `ep-01` | Pitch, stadium, side-on camera, one player who runs with the ball |

## Make your own

- `src/sim.h`: the rules (speed, ball control). Change a number at the top and play again.
- `src/main.cpp`: the drawing, camera and controls.
- `tests/`: run `./build/sim_test` after a change.
- `prompts/`: what was asked of the AI for each video.
- `./record.sh`: saves a 1080p clip of the built-in demo run (needs ffmpeg).

MIT licence: use it, change it, share it.
