# Tic-Tac-Toe (Console, C++)

## Features
- Two game modes: **Player vs Player** and **Player vs Computer**
- Three computer difficulty levels:
  - **Easy (`RandomStrategy`):** picks a random available cell
  - **Medium (`MediumStrategy`):** takes a winning move if available, blocks an immediate opponent win otherwise, and falls back to random
  - **Hard (`MinimaxStrategy`):** uses Minimax (Negamax) to play optimally
- Choose `X` or `O` and select who moves first
- Multi-round score tracking (`X` wins, `O` wins, draws) with reset and new-round options

## Build & Run
```bash
g++ -std=c++17 -Wall -Wextra OOP.cpp -o game
./game
```

## Tests
Built-in test cases cover all 8 winning lines (3 rows, 3 columns, 2 diagonals) for both `X` and `O`, as well as a full-board draw case. Run option `3` when starting the program:
```bash
./game
# Select 3 to run tests
```

## UML Class Diagram

```mermaid
classDiagram
    class Board {
        -char cells[9]
        +reset()
        +place(i, symbol) bool
        +winner() char
        +emptyCount() int
        +isDraw() bool
        +print()
    }
    class Player {
        <<abstract>>
        +char symbol
        +chooseMove(board)* int
    }
    class HumanPlayer {
        +chooseMove(board) int
    }
    class ComputerPlayer {
        +Strategy* strategy
        +chooseMove(board) int
    }
    class Strategy {
        <<interface>>
        +chooseMove(board, symbol)* int
    }
    class RandomStrategy {
        +chooseMove(board, symbol) int
    }
    class MediumStrategy {
        +chooseMove(board, symbol) int
    }
    class MinimaxStrategy {
        +chooseMove(board, symbol) int
    }
    class Game {
        -Board board
        -int xWins
        -int oWins
        -int draws
        +playRound(current, other) char
        +resetScore()
        +printScore()
    }
    Player <|-- HumanPlayer
    Player <|-- ComputerPlayer
    Strategy <|.. RandomStrategy
    RandomStrategy <|-- MediumStrategy
    Strategy <|.. MinimaxStrategy
    ComputerPlayer o-- Strategy
    Game *-- Board
    Game o-- Player
```

## Minimax Algorithm
The computer tries every empty cell, then every possible reply, until the game ends.
Each final position gets a score:

- Win: positive
- Draw: 0
- Loss: negative

Each player picks the move that is best for himself, so the score for one player
is the negative of the score for the other (this short form is called Negamax):

```text
score(move) = -score(best reply of the opponent)
```

The number of empty cells is added to the win score, so the computer prefers
a faster win and a slower loss. Because it checks all possibilities, it never loses.

## OOP Concepts
- **Polymorphism:** `Game` calls `chooseMove` on any `Player` (human or computer).
- **Inheritance and interfaces:** the `Player` hierarchy and the `Strategy` implementations.
- **Strategy pattern:** difficulty changes without modifying `ComputerPlayer`.
- **Encapsulation:** board cells and score counters are encapsulated and modified through controlled methods.
