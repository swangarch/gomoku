# Gomoku

A 19×19 Gomoku game for two local players or one player against the AI.

![Gomoku gameplay](visual/image.png)

## How to play

You need a C++20 compiler, Make, and SFML 3. From the project directory:

```sh
brew install sfml   # macOS
make install-linux  # Linux (x86-64)
make
./Gomoku            # Two players
./Gomoku --ai       # Play against the AI
```

Click an empty intersection to place a stone. White goes first. Press `A` to toggle the AI, `S` to toggle move suggestions, or `R` to reset the board. The game tracks captures and round wins.

## Basic Rule

Get five or more stones in a row horizontally, vertically, or diagonally.

## Additional Rules

- Trap two adjacent opponent stones between two of your own on a straight line to capture them. Capture ten stones to win.
- If the opponent can break your five-in-a-row with a capture on their next move, play continues.
- Creating two open threes with one move is forbidden for both players. A capture that reaches ten stones wins immediately.

## AI

The AI uses recursive minimax with alpha-beta pruning and a transposition table. It starts at a depth of one move and repeats the search at increasing depths (iterative deepening). It scores positions using line patterns and captures.

Each move has a 500 ms search budget. The solver searches nearby moves, prioritizes immediate threats and captures, and limits the number of quiet moves it explores. This lets it search deeper in the time available, at the cost of sometimes missing quieter moves. When time runs out, it keeps the best move from the last completed depth.

## Contributors

This project is made by

- [swangarch](https://github.com/swangarch) (gameplay and UI)
- [Roychrltt](https://github.com/Roychrltt) (AI algorithm)

## License

The project code is licensed under the [MIT License](LICENSE).
