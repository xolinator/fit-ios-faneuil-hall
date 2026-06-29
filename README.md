# fit-ios-faneuil-hall

> A solution to the Faneuil Hall process-synchronization problem using semaphores.

## Overview
A classic **process-synchronization** exercise (course **IOS – Operating Systems**): the **Faneuil Hall problem**, where immigrants, a judge and a confirmation phase must be coordinated. Solved with multiple processes created via `fork`, **POSIX semaphores** and **shared memory**, with all actions logged in a strict order.

## Files
- `proj2.c` / `proj2.h` — the synchronized processes
- `Makefile` — build

## Tech
C, POSIX semaphores, shared memory, `fork`, process synchronization.

## Build & run
```sh
make
./proj2 PI PG T
```

---

*Coursework from FIT VUT / BUT Brno — Faculty of Information Technology. Author: Oliver Golec (`xgolec00`).*
