# Eclipse Chess

> Where strategy meets code.

Eclipse Chess is a modern desktop chess game built from scratch in C++ using Raylib. The project combines object-oriented design with interactive gameplay, legal move validation, check and checkmate detection, special chess rules, undo/redo functionality, and text-file-based game saving and loading.

---

## About the Project

Eclipse Chess was developed as a C++ Object-Oriented Programming project to implement the logic of a complete interactive chess game from scratch.

The project focuses on applying fundamental and advanced OOP concepts to a larger software project. Each chess piece has its own behavior, while common functionality is managed through a shared base class.

The game also handles move validation, self-check prevention, checkmate and stalemate detection, game-state management, undo/redo operations, and persistent saving and loading through text files.

---

## Features

### Core Gameplay

- Interactive graphical chess board
- Click-to-select pieces
- Click-to-move gameplay
- Turn-based system
- Legal move validation
- Selected piece highlighting
- Legal move highlighting
- Piece capturing
- Turn indicator

### Chess Rules

- Check detection
- Checkmate detection
- Stalemate detection
- Self-check prevention
- Castling
- Pawn promotion

### Undo and Redo

The game maintains previous game states to support:

- Undoing moves
- Redoing previously undone moves
- Restoring the board to earlier states
- Reapplying moves after an undo operation

This required careful management of the game state to ensure that the board, pieces, and turn information remain consistent.

### Save and Load System

The game supports saving and loading through text file handling.

The saved game stores important information, including:

- Player names
- Current turn
- Board state
- Piece positions

A previously saved game can be loaded to restore the game and continue playing from the saved state.

### User Interface

- Main menu
- New game option
- Load game option
- Player name setup
- Interactive chess board
- Selected square highlighting
- Legal move highlighting
- Check status display
- Game-over screen
- Sound effects

---

## Object-Oriented Design

The project is built around the principles of Object-Oriented Programming.

All chess pieces inherit from a common `piece` base class:

```text
                         piece
                           |
        -----------------------------------------
        |         |        |        |      |      |
      pawn      rook    knight   bishop  queen  king
```

The main piece classes are:

- `piece`
- `pawn`
- `rook`
- `knight`
- `bishop`
- `queen`
- `king`

Each derived class implements its own movement behavior while sharing common properties and functionality through the base `piece` class.

The project also contains dedicated components for:

- Board management
- Player management
- Game flow
- Move validation
- Check and checkmate detection
- Save and load functionality
- Undo and redo functionality
- User interaction

---

## Technologies Used

- C++
- Object-Oriented Programming
- Raylib
- Visual Studio
- Text File Handling

---

## Project Structure

```text
Eclipse Chess/
|
|-- Assets/
|   |-- Fonts/
|   |-- ChessSounds/
|   `-- Chess Piece Textures/
|
|-- Game.cpp
|-- Game.h
|
|-- board.cpp
|-- board.h
|
|-- piece.cpp
|-- piece.h
|
|-- pawn.cpp
|-- pawn.h
|
|-- rook.cpp
|-- rook.h
|
|-- knight.cpp
|-- knight.h
|
|-- bishop.cpp
|-- bishop.h
|
|-- queen.cpp
|-- queen.h
|
|-- king.cpp
|-- king.h
|
|-- player.cpp
|-- player.h
|
`-- Source.cpp
```

---

## Getting Started

### Requirements

To build and run the project, you will need:

- Visual Studio
- A C++ compiler
- Raylib configured with the project

### Installation

Clone the repository:

```bash
git clone https://github.com/MuhammadTalhaAmin-2006/Eclipse-Chess.git
```

Open the project in Visual Studio, make sure Raylib is configured correctly, then build and run the application.

---

## Key Implementation Challenge

One of the most important challenges was determining whether a move was truly legal.

A piece may be able to move according to its normal movement rules, but the move must also not leave its own king in check.

To handle this, the game temporarily simulates a move, checks the resulting board state, and then restores the original state.

This allows the game to prevent illegal moves that would place or leave the player's own king in check.

A similar approach is also required when validating certain game actions, ensuring that every action preserves a valid board state.

---

## Game State Management

Game state management is an important part of Eclipse Chess.

The project manages information such as:

- Current board configuration
- Piece positions
- Current player's turn
- Captured pieces
- Move history
- Undo and redo states
- Saved game data

Each move can affect multiple parts of the game, so maintaining a consistent state was essential for implementing undo/redo functionality and save/load operations correctly.

---

## What I Learned

Building Eclipse Chess strengthened my understanding of:

- Object-Oriented Programming
- Classes and objects
- Inheritance
- Polymorphism
- Virtual functions
- Pointers
- Dynamic memory management
- Game state management
- File handling
- Text file saving and loading
- Undo and redo logic
- Complex rule validation
- Event handling
- GUI development with Raylib
- Designing and organizing a larger C++ project

---

## Future Improvements

- Improved animations
- Additional board themes
- Enhanced visual effects

---

## Author

**Muhammad Talha Amin**

Built as a C++ Object-Oriented Programming project.

---

If you find this project interesting, consider giving it a star.

**Eclipse Chess — Where strategy meets code.**
