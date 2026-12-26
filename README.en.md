# Nakhla Football

[النسخة العربية](README.md)

An original football game, inspired by the feel of late-90s football games. Built from zero in C++ with AI, one video at a time.
Free, open source, and runs offline on **Windows, Mac and Linux**.

![The game after video 1](docs/ep-01.png)

## Play

You need CMake and a C++ compiler. The first build downloads the graphics library (raylib) for you.

**Windows** (Visual Studio with "Desktop development with C++", in Developer PowerShell)

```powershell
cmake -S . -B build
cmake --build build --config Release
build\Release\nakhla.exe
```

**Mac and Linux** (the Linux packages are listed in [build.yml](.github/workflows/build.yml))

```bash
./play.sh          # the newest version
./play.sh ep-01    # the version from video 1 (needs a git clone, not the ZIP)
```

| | Keyboard | Controller |
|---|---|---|
| Run | Arrows or WASD | Left stick or D-pad |
| Sprint | Shift or Space | R1 / R2 |
| Stadium layers, one by one | L | |
| Restart / full screen | R / F | |

Controller support is written but has not been tested with a real controller yet.

## Versions

| Tag | What it adds |
|---|---|
| `ep-01` | Pitch, stadium, side-on camera, one player who runs with the ball |

## Make your own

Change a number at the top of [src/sim.h](src/sim.h) and play again. The drawing is in [src/main.cpp](src/main.cpp), and what was asked of the AI is in [prompts](prompts/ep-01.md).
Ideas are welcome in the video comments or as an issue.

[MIT licence](LICENSE).
