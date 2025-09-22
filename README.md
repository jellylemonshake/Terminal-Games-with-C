# Game Collection

A collection of classic arcade and puzzle games implemented in C. This repository serves as a showcase of fundamental programming concepts, console-based game development, and algorithm implementation.

Each game is a self-contained executable, built and designed to run in a standard terminal environment.

## Games Included

### 1. Asteroid Shooter
<img width="241" height="329" alt="asteroid shooter" src="https://github.com/user-attachments/assets/f2faa389-6402-4407-90a0-98bf7bbe51fe" />

A fast-paced, console-based space shooter. Players pilot a spaceship to destroy incoming asteroids, which are represented by numbers indicating their health.

**Controls:** `a` (left), `d` (right), `w` (shoot), `q` (quit)

**Key Features:**
- Dynamic asteroid spawning with variable health.
- Bullet collision detection and scoring.
- Real-time player movement and health tracking.

---

### 2. Tetris
<img width="177" height="404" alt="tetris" src="https://github.com/user-attachments/assets/3eab3dd7-4858-4ef5-849f-6a6049d39843" />

The legendary tile-matching puzzle game. Players rotate and move falling tetrominoes to complete horizontal lines, which are then cleared from the board.

**Controls:**  
- `a` (move left)  
- `d` (move right)  
- `s` (soft drop)  
- `w` (rotate)  
- `q` (quit)  

**Key Features:**
- Random tetromino generation.
- Line-clearing mechanics with scoring.
- Increasing speed as levels progress.
- Game-over detection when blocks reach the top.

---

### 3. Geometry Dash
<img width="315" height="246" alt="dash" src="https://github.com/user-attachments/assets/81ccf3c9-0ba1-4e1c-9d50-8da8a00deca3" />

A challenging infinite runner inspired by the classic Geometry Dash. Players switch between the top and bottom of the screen to avoid incoming pillars.

**Controls:** `s` (switch lanes)

**Key Features:**
- Procedurally generated fixed, floating, and diagonal pillars.
- Score-based difficulty scaling with new pillar types.
- Simple, responsive player mechanics.

---

### 4. Flappy Bird
<img width="323" height="245" alt="Flappy Bird" src="https://github.com/user-attachments/assets/e62942f0-bffc-4ad3-a6e4-d3ed598b4083" />

A re-creation of the popular mobile game. Guide a bird through a series of pipes by controlling its vertical movement.

**Controls:** `j` (jump)

**Key Features:**
- Gravity simulation and jump mechanics.
- Pillar generation with a random gap.
- Collision detection and score counter.

---


### 5. Pong
<img width="241" height="335" alt="Pong" src="https://github.com/user-attachments/assets/f21d93c1-6740-451f-81ea-8d7bf19361b7" />

A two-player classic arcade game that simulates a table tennis match. Play against an AI opponent.

**Controls:** Player 1: `w` (up), `s` (down)

**Key Features:**
- Simple AI opponent for single-player mode.
- Ball physics with wall and paddle collision.
- Real-time score tracking.

---

### 6. Snake
<img width="193" height="438" alt="Snake" src="https://github.com/user-attachments/assets/bd0d9a21-3bca-4349-a82f-e31755e68ed2" />

The timeless arcade game. Control a snake as it eats food to grow, avoiding collisions with its own body and the walls.

**Controls:** `w` (up), `s` (down), `a` (left), `d` (right)

**Key Features:**
- Dynamic snake length.
- Fruit spawning and consumption.
- Collision detection with self and boundaries.

---

### 7. Sudoku
<img width="532" height="416" alt="Sudoku" src="https://github.com/user-attachments/assets/c6e5b3e0-f581-44c1-821b-81a9c2925c92" />

A terminal-based version of the popular number puzzle game. It generates a solvable puzzle with various difficulty options.

**Controls:** Enter row, column, and value.

**Key Features:**
- Algorithm for generating solvable Sudoku puzzles.
- Hint system and health tracking.
- Multiple board sizes (4x4 and 9x9) and difficulties.

---

## Technical Details
- **Language:** C  
- **Compiler:** GCC  
- **Dependencies:** Standard C libraries (`stdio.h`, `stdlib.h`, `time.h`, `conio.h`, `windows.h`, etc.).  
  The games are designed for Windows systems due to the use of `windows.h` and `conio.h` for console manipulation.

### Compilation
To compile a specific game, use a command like:
```bash
gcc -o game_name.exe game_name.c
