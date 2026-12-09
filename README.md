# VirtualWorks C++ Programming Internship

This repository contains C++ console projects completed for the VirtualWorks C++ Programming Internship.

## Projects

### Task 1 – Basic Calculator
**File:** `calculator.cpp`

A menu-driven calculator that performs addition, subtraction, multiplication and division. It checks division by zero and allows the user to exit.

### Task 2 – Number Guessing Game
**File:** `number_guessing_game.cpp`

The computer selects a random number from 1 to 100 using `<random>`, `std::random_device`, `std::mt19937` and `std::uniform_int_distribution`. The player receives “Too High” or “Too Low” hints, and the program counts valid attempts, validates input, supports replay and tracks the best score during the session.

### Task 3 – Hotel Management System
**File:** `hotel_management_system.cpp`

A console application to display rooms, book a room, list current bookings and check out guests. It prevents a room from being booked twice while it has an active booking, calculates the bill using nights multiplied by the room's nightly rate, and stores room and booking data in text files.

### Task 4 – Tic-Tac-Toe Game
**File:** `tic_tac_toe.cpp`

A two-player 3x3 console game. Players X and O enter row and column numbers. The program rejects invalid or occupied positions, checks all rows, columns and diagonals, detects draws, supports replay and keeps scores for X, O and draws.

### Task 5 – Contact Management System
**File:** `contact_management_system.cpp`

A file-based contact manager that can add, view, search and delete contacts. It validates non-empty names, 10-digit phone numbers and duplicate phone numbers, sorts contacts by name, supports partial searches and asks for confirmation before deletion.

## Requirements

- A C++ compiler supporting C++11 or later.
- No external libraries are required.

## Compile and run

Compile each program separately:

```bash
g++ -std=c++11 calculator.cpp -o calculator
g++ -std=c++11 number_guessing_game.cpp -o number_guessing_game
g++ -std=c++11 hotel_management_system.cpp -o hotel_management_system
g++ -std=c++11 tic_tac_toe.cpp -o tic_tac_toe
g++ -std=c++11 contact_management_system.cpp -o contact_management_system
```

Run the executable created for the program. On Windows, the executable will normally have an `.exe` extension.

## Data files

- `hotel_management_system.cpp` creates and uses `rooms.txt` and `bookings.txt` in the program's working directory.
- `contact_management_system.cpp` creates and uses `contacts.txt` in the program's working directory.

Keep these data files in the same working directory when running the corresponding program so saved records can be loaded again.

## Sample test checklist

- **Hotel:** book a free room, try booking the same room again, exit and reopen the program, list bookings, then check out and verify the bill.
- **Tic-Tac-Toe:** test a win for X, a win for O, a draw, an occupied square and an out-of-range move.
- **Contacts:** add a made-up contact, try a duplicate phone number, search using part of a name or phone number, view the sorted list, delete after confirmation, then reopen the program to check saved data.

## Learning outcomes

These projects practise C++ fundamentals, functions, loops, conditionals, arrays, structures, vectors, input validation, random number generation, file handling and basic problem-solving.
