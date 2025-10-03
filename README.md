# 🕹️ Tank Shooting Game — C++ OpenGL / GLUT

A simple **2D tank shooter game** built in **C++** using **OpenGL (GLUT)**.  
Control your tank, avoid enemy fire, shoot enemies, and survive to win!

---

## ✨ Features
- 🚀 **Player-controlled tank** with keyboard movement (WASD) and shooting (Space).
- 🤖 **Enemy tanks** with basic AI movement and periodic firing.
- 💥 **Projectile system** with collision detection.
- ❤️ **Health & score system** — lose health when hit, score points for destroying enemies.
- 🏆 **Win/Lose states** with restart option (press Enter).
- 🖥️ **2D graphics rendering** using OpenGL primitives (GL_QUADS, GL_LINES).
- ⚡ ~60 FPS game loop using GLUT timers.

---

## 🛠️ Tech Stack
- **Language:** C++
- **Graphics:** OpenGL / GLUT
- **Platform:** Cross-platform (Windows, Linux, macOS)

---

## 🚀 How to Build & Run

### 🔹 Windows (Visual Studio)
1. Open `Project1.sln` in Visual Studio.
2. Make sure **OpenGL & GLUT** libraries are installed/configured.
3. Build and run the project (Debug or Release mode).

### 🔹 Linux / macOS (Terminal)
Install GLUT (e.g., `sudo apt install freeglut3-dev` on Ubuntu).
```bash
g++ test.cpp -o tank_game -lglut -lGL -lGLU
./tank_game
