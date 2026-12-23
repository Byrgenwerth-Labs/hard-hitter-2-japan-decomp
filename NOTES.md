# Hard Hitter 2, Japan (SLPS-20173, December 2001)

All 1,885 functions have the original's bytes, and `rules` has no [match] finding. [older-releases.md](https://github.com/lemiur/hard-hitter-tennis-decomp/blob/main/docs/older-releases.md) is about what this release shows
of the American one.

## Compared with the American release

- 1,860 functions are in both. The 15 characters are the same. Some tournaments have another place or prize (`game/game_wt.c`).
- **Languages:** none to choose from. The coach's texts are in `game/game_msg.c` (in the American release `msg/msg.c`), and there is no `lang/lang.c`.
- **Buttons:** circle (0x20) is yes and cross (0x40) no; the American release has them the other way round.
- **Phases:** no choice of a language, so the numbers from 3 on are one lower: 28 is the service, 30 the rally, 31 the replay, 32 the emotion.
- **Films:** MAGI.PSS and BT6000.PSS, and RenderWare's logo as two pictures.
- **Memory:** `mem/mem.c` is an older version. Its functions are called `MEM_...`, and it can count in blocks (`MEM_BlockModeStart`).
- **Unfinished business:** about 250 more `printf`, and code that is switched off by `if (0)` or a `return;` at the top. All of it is in the source, because
  this compiler kept it: `game_LockAdjust`, `game_WinkExec`, `game_MakeIcon`, the checks at the net and at the walls in game/game_anm.c and others.

## Revealed

- The types `RwMatrix` (16) and `sceMcTblGetDir` (64) were aligned. That also holds for the two other old releases.

## Not checked

- The game was not run. What the comments say about screens and rules comes from reading the code.
