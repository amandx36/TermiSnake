# 🐍 Snake Game – (C++)

A classic **console-based Snake Game** fully built in **C++** using Object-Oriented Programming and real-time non-blocking keyboard input.  


---

## Project Directory Structure

gameSnake
├── Makefile # Build automation script
├── README.md # Project documentation
├── highscore.txt # Score persistence storage
├── input.cpp # Real-time non-blocking keyboard input logic
├── logic.cpp # Core snake game logic (OOP structures)
├── main.cpp # Program entry point and game loop
├── snakePPt.pptx # Project presentation slides
└── snake_game # Compiled executable


---

##  Features

✅ **WASD Controls** – No ENTER key required  
✅ **Real-time non-blocking input** using `termios`  
✅ **OOP Design** – Snake, Food, Games classes  
✅ **Dynamic board size selection (Width & Height)**  
✅ **Adjustable speed (1 = slow → 5 = fast)**  
✅ **Self-collision detection**  
✅ **Boundary wrap-around movement**  
✅ **High score save/load system** using file I/O  
✅ **Terminal-based UI rendering**  
✅ **Makefile build system included**

---

## Requirements

- Linux or Unix terminal
- `g++` compiler supporting C++11 or higher
- Basic terminal environment

---

##  Build Instructions

Using the provided **Makefile**:

```bash
make
make run




To clean build files

make clean

Manual compilation (without Makefile)

g++ main.cpp -std=c++11 -Wall -Wextra -o snake_game
./snake_game


Game Controls
| Key   | Action     |
| ----- | ---------- |
| **W** | Move Up    |
| **A** | Move Left  |
| **S** | Move Down  |
| **D** | Move Right |
| **Q** | Quit Game  |

Game Settings

When the program starts, you can configure:

Board Width & Height

Recommended range: 20 – 40

Snake Speed

1 = Slow

5 = Fast

📁 File Responsibilities
main.cpp

Game loop execution

Speed regulation

Game flow control

logic.cpp

Snake movement & growth logic

Collision detection methods

Food spawning system

Screen rendering

High-score saving + loading

input.cpp

Terminal configuration using termios

Disables canonical mode & echo

Enables real-time non-blocking key input

Keyboard reset handling on exit

highscore.txt

Stores best scores persistently across game sessions

Gameplay Preview

![alt text](image.png)

High Score System

High scores are automatically:

Saved when game ends

Loaded at next launch

File used:highscore.txt




Future Enhancements

Terminal color support

Sound effects integration

Difficulty modes

Menu systems

Wall/obstacle maps

Multiplayer snake mode