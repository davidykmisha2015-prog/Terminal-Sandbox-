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
