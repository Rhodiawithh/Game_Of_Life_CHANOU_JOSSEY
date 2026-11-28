# The Embedded Game of Life

Conway's Game of Life in C, written under embedded-system constraints:
a 64 KiB memory budget for both grids (bit packing, 1 bit per cell)
and a real-time target of 60 Hz on a 320 × 240 grid.

ECE ING4 – Advanced C project.

## Features

- Bit-packed grid (`uint64_t` words) with a double buffer
- 4 boundary conditions: edge, torus, mirror, alive rim
- Timing statistics: average, worst case, jitter and missed frames
- Load the initial pattern from a text file, save the final grid
- In-place terminal display (ANSI escape codes)
- Command-line options

## Project structure

| File | Content |
|---|---|
| `main.c` | Command line, main loop, timing statistics |
| `world.c` / `world.h` | Bit-packed grid, Conway's rules, boundaries |
| `io.c` / `io.h` | Load, save and display the grid |
| `timing.c` / `timing.h` | Time measurement |
| `Makefile` | Compilation rules |
| `patterns/` | Example input patterns |
| `report/` | Project report |

## Build

```
make          # compile
make clean    # delete the compiled files
```

On Windows, use MinGW or WSL.

## Run

```
./lifegame --width 40 --height 20 --gens 200 --boundary torus --in patterns/glider.txt --out result.txt --target-hz 10
```

| Option | Meaning | Default |
|---|---|---|
| `--width W` | Grid width | 40 |
| `--height H` | Grid height | 20 |
| `--gens N` | Number of generations | 100 |
| `--boundary B` | `edge`, `torus`, `mirror` or `rim` | `edge` |
| `--in file` | Initial pattern (`*` alive, `.` dead) | blinker |
| `--out file` | File for the final grid | `result.txt` |
| `--target-hz HZ` | Target refresh rate | 60 |

Real-time benchmark (Step 5):

```
./lifegame --width 320 --height 240 --gens 1000 --boundary torus --in patterns/glider.txt --out result.txt --target-hz 60
```

## Authors

Rhodia CHANOU · Joany JOSSEY CONSTANTINE JEYANDRAN
