# ❌⭕ Tic-Tac-Toe Game in C

A console-based **Tic-Tac-Toe** game written in **C** featuring both **Two-Player local mode** and a **Single-Player vs. Smart Computer mode** powered by rule-based lookahead logic.

## ✨ Features

* 🤖 **Smart Computer Opponent:** Automatically spots winning moves, blocks the opponent's winning threats, prioritizes the center square, and falls back to randomized valid moves.
* 👥 **Two-Player Mode:** Supports local turn-by-turn multiplayer (`X` vs `O`) on a numbered `1–9` grid.
* 🛡️ **Input & Move Validation:** Prevents overwriting occupied cells and handles out-of-range or non-numeric inputs safely.
* 🔁 **Replay Loop:** Lets players start a new round immediately after a win or draw without restarting the program.

## 🛠️ C Concepts Used

* **2D Character Arrays (`char board[3][3]`):** Representing and rendering the 3×3 game grid cleanly in the terminal.
* **Coordinate Mapping Math:** Converting user cell inputs (`1–9`) into 2D row and column indices using `(cell - 1) / 3` and `(cell - 1) % 3`.
* **Simulated Board Lookahead:** Temporarily testing moves on the grid to evaluate win/block conditions before committing the computer's turn.
* **Random Number Generation (`srand`, `rand`):** Adding unpredictability when multiple neutral moves are available.

## 🚀 How to Compile & Run

```bash
gcc tic_tac_toe.c -o tictactoe
./tictactoe
```

