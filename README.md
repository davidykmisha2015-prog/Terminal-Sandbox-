# 🕹️ ASCII 3D Physical Sandbox

A lightweight, terminal-based 3D Raycasting engine with interactive object physics written in C++ using `ncurses`.

![ASCII 3D Physics Demo](https://github.com/user-attachments/assets/3c1c2928-c041-4a70-831f-2ce76ccf9d2c)

## ✨ Features

- **Custom 3D Raycasting Engine**: Real-time rendering inside a standard terminal using ASCII characters.
- **Interactive Physics**:
  - **Dynamic Ball**: Features rolling texture animations.
  - **Solid Cube**: Rigid shape rendering and physics response.
  - Real-time impulse-based collisions (Player-to-Object and Object-to-Object).
  - Friction and wall-bouncing mechanics.
- **Z-Buffering**: Accurate depth sorting to handle overlapping objects and walls.
- **Modular Codebase**: Well-structured code split into `game`, `map`, and `Physics` modules.

## 🚀 Quick Start (One-Liner Installation)

You can build and install the executable system-wide with a single command:

```bash
curl -fsSL [https://raw.githubusercontent.com/YOUR_USERNAME/ascii-3d-physics-sandbox/main/install.sh](https://raw.githubusercontent.com/YOUR_USERNAME/ascii-3d-physics-sandbox/main/install.sh) | bash
Once installed, simply launch the game from anywhere:Bashascii-game
🛠️ Manual BuildingRequirementsg++ compiler (supporting C++11 or higher)ncurses development library (libncurses5-dev on Debian/Ubuntu, ncurses on macOS)Build InstructionsClone the repository:Bashgit clone [https://github.com/YOUR_USERNAME/ascii-3d-physics-sandbox.git](https://github.com/YOUR_USERNAME/ascii-3d-physics-sandbox.git)
cd ascii-3d-physics-sandbox
Build using make:Bashmake
Run the binary:Bash./game
Clean up compiled build files:Bashmake clean
🎮 ControlsKeyActionWMove ForwardSMove BackwardATurn LeftDTurn RightQQuit Game📂 Project StructurePlaintext.
├── src/
│   ├── game/       # Entry point, main loop, and rendering pipeline
│   ├── map/        # World grid layout and environment data
│   └── Physics/    # Collision detection, movement, and impulses
├── Makefile        # Build configuration
├── install.sh      # Automated installation script
└── README.md       # Project documentation
📄 LicenseThis project is licensed under the MIT License — see the LICENSE file for details.
Заміни `YOUR_USERNAME` у посиланні на свій нікнейм на GitHub, і можна завантажувати!

