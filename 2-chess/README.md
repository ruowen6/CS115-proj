# 2-chess — Chess (Qt GUI)

A C++ / Qt project implementing the **COMP.CS.115: Programming 3: Interfaces** “Chess” assignment (Tampere University).  
The goal is to build a playable **GUI chess game** on top of the provided template code, by connecting Qt UI events to the game logic and implementing the missing chess piece movement rules.

## Contents of this folder

- `chess.pro` — Qt project file (open with Qt Creator / build with qmake).
- `mainwindow.hh/.cpp` (+ optional `mainwindow.ui`) — GUI implementation (board, info text, buttons).
- `chess.hh/.cpp`, `chessboard.hh/.cpp`, `chesspiece.hh/.cpp` — core game logic (template-based).
- `rook.hh/.cpp`, `bishop.hh/.cpp`, `queen.hh/.cpp`, `king.hh/.cpp` — piece subclasses implementing movement rules.
- `chess_icons.qrc` — Qt resources for piece/square images (used by the GUI).
- `instructions.txt` — short user instructions required by the assignment.

## High-level features
- An interactive **8×8 chess board** GUI that reacts to mouse clicks.
- Click-to-select a piece, then highlight allowed destination squares; click a highlighted square to move.
- An info text field showing the current game state (e.g., “White’s turn”, “Black won!”).
- Buttons for **Restart** (reset game) and **Quit**.
- Simplified rules: the game is won by **capturing the opponent’s king** (no checkmate/draw; no castling or en passant).

---

## 1) Background / Purpose

This project practices:
- Designing and implementing a **Qt graphical user interface**
- Reading and using **existing template code via public interfaces**
- Keeping a clean separation between **GUI code** and **game logic**
- Using **inheritance** by implementing chess pieces as subclasses that override movement rules

---

## 2) How to Use

### Prerequisites
- Qt 5/6 (Qt Creator recommended)
- `qmake` + a C++ compiler toolchain (Linux desktop is the target environment)

### Build with Qt (`.pro`)
Open `chess.pro` in Qt Creator **or** build from the command line:

```bash
cd 2-chess
qmake chess.pro
make
```

### Run

```bash
./chess
```

### How to play (GUI)

- Click a piece of the player whose turn it is to select it.
- The UI highlights the selected piece and the squares it can move to.
- Click a highlighted square to make the move.
- The game ends when one player captures the other player’s king.

## 3) Related / Supplementary Notes

- The template already handles turn switching and capturing; this project focuses mainly on:
  - implementing `get_allowed_moves(...)` for missing piece types (Rook, Bishop, Queen, King)
  - building the Qt GUI in `MainWindow` and connecting UI events to the `Chess` logic
- GUI images are loaded from Qt resources (`chess_icons.qrc`) using paths like `:pieces/...` (e.g., `:pieces/bl-rook-on-wt.png`).
- `instructions.txt` is included as required, describing rules and implemented features for testing.

## References & Credits
- Based on the COMP.CS.115 assignment “Chess” (GUI + piece movement logic) and its template code.