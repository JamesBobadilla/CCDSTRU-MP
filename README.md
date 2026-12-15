# CCDSTRU MP: Discrete Structures Board Game

C programs for the CCDSTRU machine project: a turn-based game on a small grid whose rules are defined with sets and conditions from discrete mathematics (for example, the board positions are the pairs (x, y) with x < 4).

## Files

| File | Purpose |
| --- | --- |
| `Untitled1.c` to `Untitled5.c` | Versions of the game, from first draft to latest |
| `Fake/` | Practice versions for items 1.2 to 1.6 |

## Build and run

```powershell
gcc -std=c99 -o game.exe Untitled5.c
.\game.exe
```

Each `.c` file is a complete program on its own, so you can compile any one of them the same way.
