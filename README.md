# TumblePop Recreation

A fan-made recreation of the classic arcade game TumblePop built from scratch using C++ and SFML.

## Features

- 3 playable levels with unique mechanics
- 4 enemy types: Ghosts, Skeletons, Invisible Men, and Chelnovs
- 2 playable characters with different abilities:
  - **Green**: Faster movement, directional vacuum (4 directions)
  - **Yellow**: Standard speed, 360-degree vacuum aiming
- Vacuum and throw mechanic to capture enemies
- Multi-kill bonus system
- Procedurally generated Level 2 with slopes
- Dynamic cloud system in Level 3

## Controls

| Key | Action |
|-----|--------|
| Arrow Keys | Move / Aim (Green) |
| W/A/S/D | Aim (Yellow character) |
| Shift (L or R) | Activate Vacuum |
| Space | Throw all captured enemies |
| E | Throw last captured enemy |
| Enter | Confirm / Start |
| R | Restart (on game over) |

### Cheat Codes (Debug Shortcuts)
| Key | Action |
|-----|--------|
| Num2 | Skip to Level 2 |
| Num3 | Skip to Level 3 |

## Requirements

- **SFML 2.6+** (Graphics, Audio, and Window modules)
- **C++17** compatible compiler
- **CMake 3.16+**

## Building

### Windows (Visual Studio)

1. Install SFML 2.6+ (or use vcpkg: `vcpkg install sfml`)
2. Generate build files:
```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

3. Run the executable from the build folder

### Linux

```bash
sudo apt-get install libsfml-dev
mkdir build && cd build
cmake ..
make
./TumblePop
```

### macOS

```bash
brew install sfml
mkdir build && cd build
cmake ..
make
./TumblePop
```

## Asset Structure

```
TumblePop-Recreation/
├── projectfinal.cpp      # Main game source
├── CMakeLists.txt        # Build configuration
├── LICENSE               # MIT License
├── README.md             # This file
└── Asset/
    ├── Font/
    │   └── 04B_19__.TTF
    ├── Sound/
    │   └── mus.ogg
    └── Sprite/
        ├── 04B_19__.TTF
        ├── block1.png
        ├── characters_animations.png
        ├── chelnov_animations.png
        ├── cloud.png
        ├── diagonal box(1).png
        ├── gameNorL_bg.png
        ├── ghost_animation.png
        ├── i_man_animations.png
        ├── lvl1_background.png
        ├── level2_grid.png
        ├── level3_background.png
        ├── lost_background.png
        ├── selectCharacter_background.png
        ├── skeleton_animations.png
        ├── starting_bg.png
        └── won_background.png
```

## Credits

- **Original Game**: TumblePop by Data East
- **Development**: Single developer project using Basic Programming and SFML

## License

This project is licensed under the MIT License - see the LICENSE file for details.

---

*This is a fan recreation for educational purposes. The original TumblePop is a trademark of Data East.*
