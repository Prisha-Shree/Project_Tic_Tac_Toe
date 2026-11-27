# Project_Tic_Tac_Toe

A two-player console-based Tic-Tac-Toe game written in C (`C11`), featuring a letter-driven menu (`[P]`, `[S]`, `[R]`, `[E]`), input validation, win and draw detection, replay support, and session score tracking.

## Team Members
- Member 1 (Lead / C Implementation): Prisha 
- Member 2: Avni
- Member 3: Vibhuti 
- Member 4: Divya 
- Member 5: Jahnvi 

## Features
- **3x3 Console Board:** Displays numbered cells (`1`–`9`) that update with `X` and `O` as players take turns.
- **Clear Menu Commands:** Uses letter choices (`[P]` Play, `[S]` Scoreboard, `[R]` Rules, `[E]` Exit), case-insensitive, to avoid confusion with board positions `1`–`9`.
- **Input Validation:** Handles non-numeric or invalid inputs, clears leftover characters from `stdin`, and blocks out-of-range or already-occupied cells.
- **Game Rules & Session Tracking:** Includes an in-app rules screen, win/draw detection across rows, columns, and diagonals, replay prompt (`Y`/`N`), and cumulative win/draw counts.

## How to Compile and Run

### Using `gcc` (C11)
```bash
gcc -Wall -Wextra -std=c11 tic_tac_toe.c -o tic_tac_toe
```