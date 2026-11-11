# Gomoku

Gomoku is a five-in-a-row game with two-player and AI modes. The AI uses the Minimax algorithm.

## Special rules

- **Capture:** Surround two adjacent opponent stones to capture them. Capture 10 stones to win. A five-in-a-row can still be defended if the opponent can break it by capturing.
- **Double three:** A move that creates two open threes at once is forbidden for both players.

![Gomoku gameplay](visual/image.png)

## Build

Requires a C++20 compiler, Make, and SFML 3.

### macOS (Homebrew)

```sh
make install-mac
make
```

### Linux

```sh
make install-linux
make
```

### Build commands

```sh
make        # Build
make re     # Rebuild
make clean  # Remove object files
make fclean # Remove object files and executable
```

## Usage

Two-player mode:

```sh
./Gomoku
```

Play against AI:

```sh
./Gomoku --ai
```
