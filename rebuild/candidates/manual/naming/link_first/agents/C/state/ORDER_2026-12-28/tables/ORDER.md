# Order of the work for four builders: names (N) and wrong copies (W)

Made by `run_all.sh` (plan2.py). Files: `ORDER.tsv` (the order), `KIT_FILES.tsv` (files of each kit), `KIT_ITEMS.tsv` (addresses and rows of each kit), `LATER.tsv` (no work, or not yet, with the reason),
`HOW.tsv` (what is left for a hand, per file), `CATALOG.tsv` (changed compiler flags), `PROOF.txt`.

**Size.** 128 kits. 3674 addresses of N and 2340 rows of W stand in kits; 344 lines in LATER. 6516 row sources, 8439 files.

| Lane | Machine | Kits | Row sources | N addresses | W rows | Check hours |
|---|---|---|---|---|---|---|
| 1 | 1 | 32 | 1502 | 843 | 491 | 25.25 |
| 2 | 1 | 32 | 1452 | 750 | 464 | 26.00 |
| 3 | 2 | 32 | 1644 | 942 | 634 | 23.75 |
| 4 | 2 | 32 | 2016 | 1139 | 751 | 23.75 |

| Kind | Kits | Row sources |
|---|---|---|
| small models | 30 | 1535 |
| proved cures | 21 | 1515 |
| text only | 11 | 1169 |
| prepared name kit | 14 | 680 |
| hard | 23 | 565 |
| shared header | 9 | 486 |
| scripted cures | 5 | 475 |
| open kit | 11 | 207 |
| thin ??_G rows | 2 | 121 |
| header switches | 2 | 0 |

**Ready.** a = only build and test: 43 kits. b = some free-text edits left: 58. c = hard: 23. Open kits of machine 2 with their own drafts: 4.

**Hours** count only the checks, as planned figures (0.5 to 1 hour a kit), not as measurements. Idle time by this plan: 2.50 h. Longest chain: 5.25 h: C_WHDR_ENG, C_NSOUND_1, C_NSOUND_2, C_NSOUND_3, C_NSOUND_4, C_NR407_6.

## How a builder works

1. Take the next kit of your lane. `./stage.sh KIT DIR` puts the finished texts into DIR, prints what is left for a hand, and writes CATALOG_EDITS.tsv. With a third argument (a tree) the texts are merged with that tree: always do this when a needed kit has landed since `ready/` was made.
2. `python3 trycheck.py KIT` compiles every row source of the kit and says: own bytes equal, wrong used copies left, calls whose name does not fit the address.
3. A kit that is held up is passed over. Take the next kit with "-" under "needs kits": it shares no file with any other kit (72 of them).
4. 280 files stand in more than one kit. The later kit names the earlier one under "needs kits"; `ready_kit/KIT/` holds the text for each step.
5. Thin rows whose host changes join unedited (`KIT_FILES.tsv`, third column).
6. `rebuild/oracles/descriptive_names.tsv` only gets lines at its end. It is left out of the file lists.
7. Lines of state `auto` in HOW.tsv were written by script and proved by a compile (`AUTO.tsv`: per file what was done and the proof; made by `auto.sh`, laid over by `run_all.sh`). A line that begins with `[script: ...]` was tried by script: the bracket says what failed.
