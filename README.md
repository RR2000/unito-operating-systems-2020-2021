# Taxicab Game (Operating Systems 2020-2021)

Lab project for the Operating Systems course (Sistemi Operativi) at the University of Turin, academic year
2020-2021, plus the small lab exercises written while studying for it.

C (C89) on Linux, with processes and System V IPC: message queues, semaphores and shared memory.
The program talks Italian (questions, messages, comments in the code).

## What the assignment asked

A city of taxis, where every taxi is a process:

- the city is a grid of `SO_WIDTH` x `SO_HEIGHT` cells, fixed at compile time; `SO_HOLES` random cells are
  buildings that cannot be crossed, and no two buildings can touch, not even diagonally;
- each cell has a random capacity (how many taxis can be in it at the same time) and a random crossing time
  in nanoseconds;
- `SO_SOURCES` processes, each bound to a cell, create ride requests (from their cell to a random cell) on a
  message queue or a pipe, at a regular pace and also every time they receive a signal from the terminal;
- `SO_TAXI` processes take the requests; a request can be served only by a taxi standing in its starting cell;
  taxis move horizontally and vertically, and crossing a cell is a `nanosleep` as long as its crossing time;
- a taxi that cannot move for `SO_TIMEOUT` seconds dies, its ride is "aborted", and a new taxi is created;
- a master process prints the cell occupation every second and, after `SO_DURATION` seconds, the number of
  rides done, not served and aborted, the map with the sources and the `SO_TOP_CELLS` most crossed cells, and
  the taxis that drove the most cells, made the longest ride and took the most customers;
- all parameters except the map size are read at run time; the code is split in modules, built with `make`
  and compiled with `gcc -std=c89 -pedantic`; all IPC objects are removed at the end.

## How it is made

- `main.c`: the master. It reads the parameters, builds the map, forks the taxis, the sources and a process
  that prints the occupation every second, waits for all of them and prints the final report.
- `libraries/map.c`: the grid, the buildings, the sources and the next step of a taxi towards its destination.
- `libraries/semaphore.c`: one semaphore per free cell, set to the cell capacity; a taxi enters a cell with
  `semtimedop` and waits at most `SO_TIMEOUT` seconds.
- `libraries/messages.c`: a single message queue for all the requests. Sources send one every 100 ms and one
  more on `SIGUSR1`.
- `libraries/stats.c`: statistics in shared memory, one semaphore for each kind of statistic.

## Build and run

Linux, `gcc` and `make`:

```sh
make
./TaxicabGame
```

Run it from the repository root: it builds its IPC keys with `ftok()` on its own source files.

It asks whether to use a preset (`1`, then `0` for "dense" or `1` for "large") or to type every parameter
(`0`), shows the map and waits for Enter. While it runs, `kill -SIGUSR1 <pid>` (the pid is on screen) makes a
source create one more request.

The map size is in `libraries/map.h` (`SO_WIDTH` 20, `SO_HEIGTH` 10): change it and rebuild to try the
"large" map of the assignment (60 x 20).

**Warning:** the program starts with `ipcrm -a`, which removes every System V message queue, semaphore set and
shared memory segment of the current user, not only its own. Do not run it next to other programs that use them.

A short run with small values, the same as the CI:

```sh
sh tests/smoke.sh            # 3 seconds
DURATION=10 sh tests/smoke.sh
```

## What works and what does not

Works:

- it builds with `gcc -std=c89 -pedantic` (checked with gcc 12, 13 and 14);
- the map follows the rules (buildings never touch), the taxis and the sources are real processes, cells are
  guarded by semaphores, requests go through a message queue, `SIGUSR1` adds a request;
- the occupation map every second and the final report with the top cells in colour;
- at the end no IPC objects are left.

Does not work, or only partly:

- taxis do not drive to the starting cell of a request. A taxi takes the next request from the queue and serves
  it only if it is already standing on that source; otherwise the request is counted as "not served" and lost.
  So most requests are lost: a 20 second "dense" run ends with about 7 rides done, 1990 not served, 2 aborted;
- a taxi that waits too long on a cell ends, but no new taxi takes its place;
- taxis start looking for requests as soon as they are created, without waiting for the others, and every
  process sets its own `alarm(SO_DURATION)` instead of a single alarm in the master;
- if the parameters do not allow a valid city (too many buildings), it says how many it could place and goes
  on, instead of stopping;
- `SO_TOP_CELLS` must not be larger than the number of cells (200 with the default map);
- with the output redirected to a file or a pipe, some lines appear many times (buffers copied by `fork`).

## Changes made in 2026

The first commit is the code as it was in February 2021. To publish it:

- `libraries/map.c`: width and height were swapped in some bound checks, so a taxi could not reach the right
  part of the map and the code could read outside of it;
- `main.c`: without a preset, every parameter was asked except `SO_TOP_CELLS`, which stayed uninitialised; it is
  now the last question;
- `Makefile` with a `CC` variable and a `clean` target, `.gitignore`, `tests/smoke.sh` and the GitHub Actions CI.

## Lab exercises

`exercises/` has the small programs written in the lab, in C, one folder each:

| folder | topic |
|---|---|
| `0` | `fork`, a child writes a file and the parent reads it (needs `pippo.txt`) |
| `1` | 20 children roll a die, the parent sums the exit codes |
| `2` | `execvp` of another program (`figlio.c`, build it as `figlio.out`) |
| `3` | `alarm` and signals: guess the number before the time runs out |
| `4`, `5` | pipes between parent and child |
| `6` | pipe and signals: children send numbers, the parent kills the lowest each round |
| `7` | System V message queue |
| `8` | message queue in a small module, with a `Makefile` |
| `9` | semaphores in a small module, with a `Makefile` |

Build one with `gcc -o exercise main.c` in its folder, or `make` in `8` and `9`.
