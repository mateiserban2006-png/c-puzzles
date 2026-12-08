# C Puzzles: Window Join, Akari & Helicopters

Three small command-line programs written in C (C99), each solving a different problem with functions, arrays and matrices:

| Program | What it does |
|---|---|
| `window_join` | Reads a timestamped stream of numbers and prints the LCM and GCD of every pair that falls inside a time window |
| `akari` | Fills in the lit cells of an **Akari** (Light Up) puzzle grid, or checks whether a grid follows the rules |
| `helicopters` | Checks helicopters that landed on a field divided into squares and finds the ones that landed badly |

All programs read from `stdin` and write to `stdout`.

## Build

Requirements: `gcc` and `make` (Linux or WSL).

```bash
make          # builds window_join, akari and helicopters
make clean    # removes the executables
```

The code compiles with `-Wall -Wextra -std=c99` without warnings.

---

## 1. Window Join

### The problem

The input is a stream of pairs `t x`, where `t` is a timestamp (strictly increasing) and `x` is a value. For every two entries whose timestamps are at most `window` units apart, the program prints the **LCM** and the **GCD** of their values. The pairs are printed in order of the earlier timestamp, then the later one.

### Input / output

```
window
t1 x1
t2 x2
...
0 0          <- end of stream (not processed)
```

Each output line is `LCM GCD` for one pair.

### Example

```bash
$ ./window_join
3
1 12
3 18
5 8
10 7
0 0
36 6
72 2
```

Only the pairs (t=1, t=3) and (t=3, t=5) are at most 3 time units apart.

### Implementation

- `gcd` computes the greatest common divisor with Euclid's algorithm (recursive).
- `lcm` uses the formula `lcm(a, b) = a / gcd(a, b) * b`. Dividing first keeps the intermediate result from overflowing.
- In `main`, the timestamps and values are stored in two arrays. Two nested `for` loops compare each entry with the ones after it. Since timestamps are sorted, the inner loop stops as soon as the difference is larger than `window`.
- All values are `unsigned long long`, so 64-bit numbers are supported.

---

## 2. Akari (Light Up)

### The puzzle

Akari is a logic puzzle played on a rectangular grid of white and black cells. Bulbs are placed on white cells, and each bulb lights its own cell and the whole row and column in every direction until a black cell or the edge of the grid. The rules are:

- two bulbs must not light each other (no two bulbs on the same row or column without a black cell between them);
- a black cell with a number `0`-`4` must have exactly that many bulbs next to it (up, down, left, right). While the puzzle is still unfinished, it may have fewer.

### Grid encoding

| Symbol | Meaning |
|---|---|
| `L` | bulb |
| `#` | black cell without a number |
| `0`-`4` | numbered black cell |
| `-` | white cell |
| `x` | lit cell / cell where no bulb can be placed |

### Modes

The first line of the input selects the mode, followed by the grid size `n m` and the grid itself (characters separated by spaces).

**Mode 1 - fill in the grid.** Every white cell lit by a bulb is marked with `x`. If a numbered black cell already has all of its bulbs, its remaining white neighbours are marked with `x` too, since no other bulb can go there.

```bash
$ ./akari
1
5 5
- - # - -
- 1 - - L
- - - 1 -
L - - - -
- - 0 - -
x - # - x
x 1 x x L
x - - 1 x
L x x x x
x x 0 x x
```

**Mode 2 - validate the grid.** Prints `ichi` if the grid follows the rules and `zero` if it doesn't ("one" and "zero" in Japanese, a nod to the puzzle's origin). For example, the grid above with the first line changed to `2` prints `ichi`. If another bulb is added at the end of row 3 (`L - - - L`), it prints `zero`, because the two bulbs light each other.

### Implementation

- `is_black_cell` - checks if a cell is black (`#` or a digit `0`-`4`).
- `light_from_bulb` - starting from a bulb, goes up, down, left and right and marks white cells with `x` until it reaches a black cell or the edge.
- `count_adjacent_bulbs` - counts the bulbs next to a black cell.
- `check_bulbs_same_line` - for every bulb, looks in all four directions and fails if it finds another bulb before reaching a black cell.
- `check_numbered_black_cells` - first builds a separate matrix with every lit cell. Then, for every numbered cell:
  - fails if it has more bulbs than its number (or any bulb, for a `0`);
  - if it has fewer bulbs, counts the neighbours where a bulb could still go (white and not lit). If there aren't enough of them, the grid can never be completed, so it fails.
- `valid_solution` - combines the two checks above for mode 2.
- `light_black_cell_neighbors` - marks with `x` the white neighbours of a numbered cell that already has all of its bulbs.
- `main` - reads the grid. In mode 1 it lights up the grid from every bulb, then handles the completed numbered cells and prints the grid. In mode 2 it prints the result of `valid_solution`.

---

## 3. Helicopters

### The problem

A field is divided into `n x m` squares, numbered from 1. A matrix of `0` and `1` shows which squares are sensitive to a helicopter's shadow (`0` = affected by shadow, `1` = not affected).

Each helicopter stands on 3 wheels that form an **isosceles right triangle** with its legs parallel to the edges of the field. A helicopter is given as `r1 c1 r2 c2 s`: the two ends of the hypotenuse and the position of the right-angle corner, above (`s = 1`) or below (`s = -1`) the hypotenuse.

- If the hypotenuse is not diagonal (it is horizontal, vertical, or not at 45°), the helicopter is badly positioned and an error message is printed.
- A helicopter **landed wrong** if more than half of the squares under its triangle are affected by shadow.

The program prints, in this order: the error messages, the number of helicopters that don't affect any square, the number of helicopters that landed wrong, and the indices of those helicopters.

### Example

```bash
$ ./helicopters
5 6
1 1 1 0 0 1
1 1 1 0 0 1
1 1 1 1 1 1
0 0 1 1 1 1
1 0 1 1 1 1
4
1 1 3 3 -1
1 4 1 6 1
4 1 5 2 1
1 6 2 5 -1
Helicopter 2 is not positioned correctly!
1
1
3
```

- Helicopter 1 covers only unaffected squares.
- Helicopter 2 has a horizontal hypotenuse, so it is invalid.
- Helicopter 3 covers 3 squares, all of them affected, so it landed wrong.
- Helicopter 4 covers 1 affected square out of 3, which is fine.

### Implementation

- `swap` - swaps two values. It is used to make sure `(r1, c1)` is always the upper end of the hypotenuse, so there are fewer cases to handle.
- `check_shadow` - adds a square to the total count of the triangle and also counts it if it is affected by shadow.
- `main` - for every helicopter:
  1. puts the upper end of the hypotenuse first;
  2. computes the row and column differences `dr` and `dc`. If `|dr| != |dc|` or one of them is 0, the helicopter is invalid;
  3. the leg length is `L = |dr|`. Depending on `s` (corner above or below) and on which way the hypotenuse goes (left or right), it goes through the triangle row by row and calls `check_shadow` on every square;
  4. at the end it checks whether no square was affected, or whether more than half were.
