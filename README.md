# Pong

A two-player Pong game written in C++ with the **SGG (Simple Game Graphics)** library.
Built as a university C++ assignment, with a focus on object-oriented design.

## Features

- Two-player local game (first to **10 points** wins)
- Start menu, pause menu and game-over screen
- Sound effects on paddle hits and scoring
- Textured paddles and background

## Controls

| Action | Key |
| --- | --- |
| Player 1 move up / down | `W` / `S` |
| Player 2 move up / down | `Up` / `Down` arrows |
| Pause / resume | `P` |
| Menu: new game / exit | `1` / `2` |
| Pause menu: continue / main menu / exit | `C` / `M` / `E` |

## Project structure

| File | Responsibility |
| --- | --- |
| `main.cpp` | Window setup, input handling, update/draw callbacks |
| `GameObject.h/.cpp` | Abstract base class (`update`, `draw`, active flag, unique id) |
| `Paddle.h/.cpp` | Player paddle: movement, clamping to the screen, drawing |
| `ball.h/.cpp` | Ball movement, wall/paddle collisions, scoring triggers |
| `GameState.h/.cpp` | Owns all game objects, score, menu and pause state |

`Paddle` and `Ball` inherit from `GameObject`, and `GameState` stores them
polymorphically and calls `update()` / `draw()` on each.

## Building (Windows, Visual Studio 2022)

The project uses the v143 toolset and the **x64** configurations.

1. Install Visual Studio 2022 with the *Desktop development with C++* workload.
2. Get the SGG library (headers and compiled libs) and place it next to the
   solution, as the project expects:
   - headers in `include/sgg/` (`graphics.h`, `scancodes.h`)
   - libraries in `lib/` (`sggd.lib` for Debug, `sgg.lib` for Release)
3. Put the game assets in `bin/assets/`:
   - `pongpong.png`, `paddle_left.png`, `paddle_right.png`, `arial.ttf`
   - `audio/pong.wav`, `audio/win.wav`
4. Open `Pong.vcxproj`, select **x64** and press **F5**.
   The debugger working directory is `bin/`, so the assets are found.

> The SGG library is a third-party library and is not included in this repository.

## License

Add a license of your choice (e.g. MIT) in a `LICENSE` file.
