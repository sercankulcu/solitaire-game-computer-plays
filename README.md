# Computer Plays Solitaire

[![build](https://github.com/sercankulcu/solitaire-game-computer-plays/actions/workflows/build.yml/badge.svg)](https://github.com/sercankulcu/solitaire-game-computer-plays/actions/workflows/build.yml)
![C++11](https://img.shields.io/badge/C%2B%2B-11-blue)

A small C++ program in which the computer plays a patience (solitaire) card game by itself. It can
play one game and show every move, or play thousands of games and report how often it wins. It is
a compact example of simulating a card game: shuffling, piles as stacks, and rules as conditions.

## The game

- The 52 cards are shuffled into a stock.
- Cards are turned from the stock onto a waste pile **three at a time**. Only the top card of the
  waste pile can be played; after it is played, the card under it becomes playable.
- Every suit has **two foundations**: an *up* pile that starts with the ace and is built up
  (A, 2, 3, …) and a *down* pile that starts with the king and is built down (K, Q, J, …).
- When the stock is empty, the waste pile is turned over and becomes the new stock.
- The game ends when a whole pass through the stock plays no card. The computer **wins** when all
  52 cards are on the foundations.

## Building

Any C++11 compiler works:

```bash
g++ -std=c++11 -O2 -Wall -o solitaire main.cpp
```

The repository is also a Dev-C++ project (`Project1.dev`): open it in Dev-C++ and press F11
(Compile & Run).

## Running

```bash
./solitaire                  # play one game and print every pass
./solitaire --seed 3         # play the game with shuffle seed 3 (the same game every time)
./solitaire --quiet          # print only the result
./solitaire --games 100000   # play 100,000 games and print statistics
```

Part of the output of `./solitaire --seed 7`:

```text
Pass 1 (52 cards in the stock)
  turned 3C 6S KC  ->  played KC
  turned 8D 10S KH  ->  played KH
...
Foundations:
  Hearts: up to -, down to 7H
  Clubs: up to 6C, down to JC
  Diamonds: up to 4D, down to -
  Spades: up to 4S, down to KS

The computer is stuck. 25 of 52 cards placed in 6 passes.
```

Cards are written as rank and suit: `AH` is the ace of hearts, `10S` the ten of spades, `QC` the
queen of clubs and `KD` the king of diamonds.

Statistics for 100,000 games with seed 1:

```text
Wins: 22593 (22.593%)
Average cards placed: 27.4118 of 52
```

## How it works

`main.cpp` holds the whole program:

- A card is a number from 0 to 51: the suit is `card / 13` and the rank `card % 13`.
- The stock and the waste pile are `std::vector`s used as stacks; `std::shuffle` with a seeded
  `std::mt19937` deals the deck.
- `Foundations::tryPlace` holds the rules: a card goes on the up pile of its suit if it is the next
  rank up, or on the down pile if it is the next rank down.
- `play` repeats passes through the stock until a pass plays no card or all cards are placed.

## License

[MIT](LICENSE)
