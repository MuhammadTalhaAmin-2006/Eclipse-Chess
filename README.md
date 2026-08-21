# Eclipse Chess

> Where strategy meets code.

Eclipse Chess is a modern desktop chess game built from scratch in C++ using Raylib. Inspired by the scale and imagination of *Interstellar*, the project combines object-oriented design with interactive gameplay, complete chess rule validation, game-state management, undo/redo functionality, and text-file-based saving and loading.

---

## Screenshots

### Main Menu

![Main Menu](Images/main-menu.png)

### Theme Selection

![Theme Selection](Images/theme-selection.png)

### Player Setup

![Player Setup](Images/player-setup.png)

### Gameplay

![Gameplay](Images/move-highlight.png)

### Check

![Check](Images/check.png)

### Checkmate

![Checkmate](Images/checkmate.png)

### Pawn Promotion

![Pawn Promotion](Images/pawn-promotion.png)

---

## About the Project

Eclipse Chess was developed as a C++ Object-Oriented Programming project to implement a complete interactive chess game from scratch.

The project focuses on applying OOP concepts to a larger software system. Each chess piece has its own movement behavior, while common functionality is managed through a shared base class.

Beyond basic piece movement, the game handles legal move validation, self-check prevention, check and checkmate detection, stalemate detection, special chess rules, game-state management, undo/redo operations, and persistent saving and loading through text files.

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
- Captured piece tracking
- Turn indicator
- Theme selection

### Chess Rules

- Check detection
- Checkmate detection
- Stalemate detection
- Self-check prevention
- Castling
- En passant
- Pawn promotion

### Undo and Redo

The game maintains previous game states to support:

- Undoing moves
- Redoing previously undone moves
- Restoring the board to earlier states
- Reapplying moves after an undo operation

This required careful game-state management to ensure that the board, pieces, captured pieces, and turn information remain consistent.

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
- Theme selection
- Interactive chess board
- Selected square highlighting
- Legal move highlighting
- Check status display
- Game-over screen
- Undo and redo controls
- Save functionality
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
- Special move handling
- Save and load functionality
- Undo and redo functionality
- User interaction
- Theme management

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
|-- Images/
|   |-- main-menu.png
|   |-- theme-selection.png
|   |-- player-setup.png
|   |-- move-highlight.png
|   |-- check.png
|   |-- checkmate.png
|   `-- pawn-promotion.png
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

## Key Implementation Challenge

One of the most important challenges was determining whether a move was truly legal.

A piece may be able to move according to its normal movement rules, but the move must also not leave its own king in check.

To handle this, the game temporarily simulates a move, checks the resulting board state, and then restores the original state. This allows the game to prevent illegal moves that would place or leave the player's own king in check.

The same focus on state consistency was important throughout the project, especially for special moves, undo/redo functionality, and saving/loading games.

---

## Game State Management

Game state management is a central part of Eclipse Chess.

The project manages information such as:

- Current board configuration
- Piece positions
- Current player's turn
- Captured pieces
- Move history
- Undo and redo states
- Saved game data

A single move can affect multiple parts of the game at once. Maintaining a consistent state was therefore essential for ensuring that gameplay, special moves, undo/redo operations, and save/load functionality all work reliably together.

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
- Text-file saving and loading
- Undo and redo logic
- Complex rule validation
- Event handling
- GUI development with Raylib
- Designing and organizing a larger C++ project

---

## Author

**Muhammad Talha Amin**

Built as a C++ Object-Oriented Programming project.

---

**Eclipse Chess — Where strategy meets code.**
