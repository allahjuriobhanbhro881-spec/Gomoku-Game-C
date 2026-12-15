# Gomoku – Five in a Row (C)

A terminal-based implementation of **Gomoku**, also known as **Five in a Row**, developed in C as a first-semester Programming Fundamentals project at **FAST-NUCES**.

The project focuses on applying core programming concepts to a playable game: managing turns, validating moves, working with a 2D board, and checking winning conditions.

## About the Game

Gomoku is a two-player strategy game played on a grid. Players take turns placing their symbols on empty cells. The objective is to be the first player to make **five consecutive symbols** in a horizontal, vertical, or diagonal direction.

This project uses a **10 × 10 board** and supports:

- **Player vs Player** – two people take turns on the same computer.
- **Player vs CPU** – play against the computer.
- **Terminal-based interface** with colored symbols and board display.
- **Move validation** to help prevent invalid or occupied-cell selections.
- **Win detection** for horizontal, vertical, and diagonal lines.

> Note: The exact CPU strategy and available difficulty options depend on the version of the source code uploaded to this repository. Describe only the options present in that version.

## Built With

- **Language:** C
- **Compiler:** GCC (or another standard C compiler)
- **Environment:** Terminal / Command Prompt

## Concepts Practiced

- Functions and modular programming
- Two-dimensional arrays
- Loops and conditional statements
- Input validation
- Game-state and turn management
- Algorithmic thinking and problem-solving
- Win-condition checking in multiple directions

## How to Compile and Run

### Windows (GCC)

Open a terminal in the project folder and compile:

```bash
gcc Gomoku.c -o Gomoku
```

Run the program:

```bash
.\Gomoku.exe
```

If your source file has a different name, replace `Gomoku.c` with its actual filename.

### Linux / macOS

```bash
gcc Gomoku.c -o Gomoku
./Gomoku
```

## How to Play

1. Compile and run the program.
2. Choose a game mode from the menu.
3. Follow the on-screen prompts to enter your move.
4. Players take turns placing their symbols on the board.
5. The first player to make five consecutive symbols in a valid direction wins.

Use the prompts displayed by the program for the exact input format and controls.

## Project Structure

```text
Gomoku-Game-C/
├── Gomoku.c
└── README.md
```

The source filename shown above is an example. Your uploaded `.c` file may have a different name.

## Learning Experience

I developed this project independently as part of my first-semester Programming Fundamentals work at FAST-NUCES.

One of the most challenging parts was building the game logic for **Player vs Player**, followed by implementing the **Player vs CPU** mode. I wanted to work through the logic myself instead of relying on AI to generate the game, because my main goal was to strengthen my programming fundamentals, logical thinking, debugging, and problem-solving skills.

The project helped me understand how individual programming concepts come together when building and managing a complete program.

## Future Improvements

Possible areas for further development include:

- Improving CPU decision-making
- Adding more difficulty options
- Enhancing the interface and gameplay experience
- Adding additional game-management features

## Author

**Allah Jurio**  
BS Computer Science / Software Engineering student – FAST-NUCES, Karachi

---

*Created as a learning project for Programming Fundamentals.*
