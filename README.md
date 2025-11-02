# 🚀 Space Shooter Game (C++ & SFML)

A simple yet exciting 2D **Space Shooter Game** built in **C++** using **SFML 2.6.1**.  
This project demonstrates **object-oriented design**, **game loops**, **texture/sound management**, and **collision detection** — perfect for a C++ portfolio project.

---

## 🧠 Features
- Player-controlled spaceship with movement & shooting
- Multiple enemy types spawning dynamically
- Collision detection (bullet vs enemy)
- Power-ups and scoring system
- Background music & sound effects
- Game over and restart mechanism
- Modular code with classes (Player, Enemy, Bullet, etc.)

---

## 🗂 Folder Structure

SpaceShooter/
│
├── include/ → Header files
├── src/ → Source code
├── assets/ → Textures, fonts, and sounds
├── CMakeLists.txt → Build configuration
├── .gitignore
└── README.md



---

## ⚙️ Build Instructions

### 🧩 Prerequisites
- C++17 compiler (MinGW recommended)
- [CMake](https://cmake.org/download/)
- [SFML 2.6.1](https://www.sfml-dev.org/download.php)

### 🪄 Steps to Build & Run

```bash
# 1️⃣ Open terminal inside project root
cd SpaceShooter

# 2️⃣ Create build directory
mkdir build && cd build

# 3️⃣ Configure CMake (update SFML path accordingly)
cmake -G "MinGW Makefiles" -DSFML_DIR="C:\SFML-2.6.1-windows-gcc-13.1.0-mingw-64-bit\SFML-2.6.1\lib\cmake\SFML" ..

# 4️⃣ Build the project
cmake --build . --config Release

# 5️⃣ Run the executable
./SpaceShooter.exe

🎮 Assets & DLLs

You must place the required .dll files from the SFML bin directory beside your built executable (in build/).

Also ensure that the assets/ folder (containing textures, sounds, and fonts) exists next to the executable when you run the game.

build/
├── SpaceShooter.exe
├── sfml-graphics-2.dll
├── sfml-audio-2.dll
├── sfml-window-2.dll
├── sfml-system-2.dll
└── assets/

🧰 Tech Stack

C++17

SFML 2.6.1

CMake Build System

🧑‍💻 Author

Gouthami Golla
📧 gouthami4618@gmail.com
🌐 https://github.com/gouthami678

🏁 License

This project is open source under the MIT License.


---

## ⚙️ Step 3: Initialize Git & Commit

Now run these commands (from inside your project root):

```bash
git init
git add .
git commit -m "Initial commit: Space Shooter Game with SFML"
git branch -M main
git remote add origin https://github.com/<your-username>/SpaceShooter.git
git push -u origin main




