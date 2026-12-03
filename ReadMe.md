# Cyber Infiltration

A top-down 2D tactical stealth game built in C++17 with SFML and Box2D for **SET09121 Games Engineering**.

Infiltrate 3 security sectors, avoid patrolling guards and their ray-casted vision cones, hack all computer terminals, and exfiltrate through the unlocked exit door.

## Project Structure

```
stealth_game/
├── src/                    # Game source code, ECM engine, physics wrapper, level loader
├── assets/                 # Fonts, 8-bit sprites, audio SFX, and level maps
├── bin/                    # Compiled Release executable and shared libraries
├── lib/
│   ├── SFML/               # SFML 2.6.2 (bundled locally)
│   └── box2d/              # Box2D 3.1.0 (bundled locally)
├── CMakeLists.txt
└── ReadMe.md
```

## Required Libraries & Versions

All third-party libraries are bundled under `lib/` (no internet fetching required during configuration):

| Dependency | Version | Notes |
| :--- | :--- | :--- |
| **C++ Compiler** | C++17 | GCC 9+, Clang 12+, or MSVC 2022 |
| **CMake** | ≥ 3.22 | Required by Box2D 3.1.0 |
| **SFML** | 2.6.2 | Graphics, Window, System, Audio (`lib/SFML`) |
| **Box2D** | 3.1.0 | 2D physics, collisions, and raycasts (`lib/box2d`) |

### Linux System Packages (for building SFML from source)
On Ubuntu / Debian:
```bash
sudo apt install build-essential cmake libx11-dev libxrandr-dev libxcursor-dev \
  libxi-dev libudev-dev libgl1-mesa-dev libopenal-dev libflac-dev \
  libvorbis-dev libfreetype6-dev
```

## How to Compile & Run (Release)

### Linux / macOS
```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
./build/bin/stealth_game
```

### Windows 11 x64 (Visual Studio / MSVC)
```powershell
cmake -B build -S .
cmake --build build --config Release
.\build\bin\Release\stealth_game.exe
```
Required SFML `.dll` files, `openal32.dll`, and the `assets/` folder are automatically copied next to the executable on build.

## Controls

| Action | Key |
| :--- | :--- |
| Move | `W A S D` or Arrow Keys |
| Sneak (reduces guard sight range, uses stamina) | Hold `Shift` |
| Hack Terminal (when nearby) | Hold `E` |
| Start / Next Sector / Retry | `Space` / `Enter` |
| Restart Current Sector | `R` |
| Return to Main Menu | `Tab` |
| Toggle Fullscreen | `F11` |
| Cycle Resolution (`800x650` / `1280x720` / `1920x1080`) | `F10` |
| Quit Game | `Esc` |
