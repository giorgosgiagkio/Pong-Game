# Pong

A two-player Pong game written in C++ with the **SGG (Simple Game Graphics)** library.
Built as a university C++ assignment, with a focus on object-oriented design.

## Features

- Two-player local game (first to **10 points** wins)
- Start menu, pause menu and game-over screen
- Sound effects on paddle hits and scoring
- Textured paddles and background


## How to Run the Game

### Requirements
- Windows
- Visual Studio 2022
- Desktop development with C++ workload
- SGG (Simple Game Graphics) library

### Setup

Before running the game, make sure the SGG library is available next to the Visual Studio solution.

The project expects the following files:
- `include/sgg/graphics.h`
- `include/sgg/scancodes.h`
- `lib/sggd.lib` (Debug)
- `lib/sgg.lib` (Release)

### Run

1. Open `Pong.sln` in Visual Studio 2022.
2. Select the `x64` platform.
3. Choose Debug or Release.
4. Press `F5` to build and run the game.

The debugger uses `bin/` as its working directory, so the game can load its assets correctly.

**Note:** The SGG library is not included in this repository. You need to obtain it separately.


