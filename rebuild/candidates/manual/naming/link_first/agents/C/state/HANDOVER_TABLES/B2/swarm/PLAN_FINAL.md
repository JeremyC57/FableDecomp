# Checked plan for lanes 3 and 4 (28 December, 21:42 UTC; hours count from 21:40, no pauses)

Table: `PLAN_FINAL.tsv`. Model: `fin_sim.py`, `fin_run.py` (output `fin_run.out`), `fin_out.py`; shared files: `fin_pairs.py`. "Est." = estimate.

## Result
**The present order is as good.** What counts is six agents, two builds, the five joined kits and a second trial place, not the sequence. This plan keeps C's published waves (`SCHEDULE.tsv` on FullDecomp-C, 21:38) and moves only what breaks a link or stands idle.

| Way of working (model) | Last landing | 60 runs with random times, median (10 to 90 %) |
|---|---|---|
| Two builders, order file | 33.2 h | 37.3 (34.2 to 38.7) |
| Swarm of 6, order file | 21.0 h | 21.8 (20.7 to 23.2) |
| the same with the five joined kits | 19.9 h | 20.6 (19.7 to 21.6) |
| C's waves | 19.6 h | 20.4 (19.5 to 21.3) |
| First plan (PLAN.md) | 19.7 h | 20.2 (19.4 to 21.0) |
| **This plan** | **19.4 h** | **20.0 (19.2 to 21.1)** |

- Gain over C's waves 0.3 h (0.0 to 0.8), over the order file with joins 0.7 h (-0.4 to 1.2). With two trial places: -0.1 and -0.2 h, so nothing.
- All cases tried with six agents and two builds: 16.6 to 28.0 h. The gain over two builders lies between 1 and 31 h (est.).
- The model needs 78 landings in 12 hours for all four lanes. The record since 24 December is 59 in 12 hours and 94 in 24 (git log). At that pace the 119 landings take more than 24 h.

## Limits
- **Trial place:** 17.6 h of work if 30 % of the test time compiles there (est.; error controls measured at 0.07 and 0.33 min a test). A second place gives 17.0 h. Try it only beside one build or a gate: the load was 6.4 on 4 processors at 21:39 with two build lines.
- **Reading by C:** 15.7 h at 8 min a kit. Measured: 8.5 min median from commit to gate start for 14 kits of 40 rows and more, waiting included. At 10 min the end is 20.7 h, and a second trial place no longer helps.
- **Landing, all four lanes:** 13.7 h. Two builds and gate: 30.2 h on two places.

## Waves (an order, no barrier)
| Wave | Kits | Hand work from | Landed |
|---|---|---|---|
| 0 | C_GETSUBDEF_1 (closing checks), C_NSOUND_1 (builds again) | - | 0.5 / 1.9 |
| 1 | C_GETSUBDEF_3, C_GETSUBDEF_2, C_NMIX_1, C_WCURE_16, C_NTEXT_8, C_NSOUND_2 | 0.0 | 1.1 to 3.8 |
| 2 | C_NSOUND_3, C_WSCRIPT_1, C_NSTL_1, C_NHEAD_3, C_WSCRIPT_2, C_NMIX_17 | 0.8 | 4.4 to 6.0 |
| 3 | C_NENGINE_1 + _2 + _3, C_NTEXT_2, C_NCURE_6, C_NTEXT_1, C_NTEXT_7, C_NMIX_11 | 2.5 | 6.3 to 8.4 |
| 4 | C_NSOUND_4, C_NHEAD_1, C_NHEAD_4, C_WSCRIPT_5, C_NCURE_20, C_NMIX_14 | 4.9 | 7.9 to 10.0 |
| 5 | C_NMIX_24, C_NCURE_21, C_NCURE_17, C_WSCRIPT_4, C_NTEXT_6, C_NMIX_18 | 6.6 | 9.8 to 12.3 |
| 6 | C_NTEXT_3, C_NCURE_7, C_NMIX_13, C_WSCRIPT_3, C_NHARD_6 + _10, C_NTEXT_4 | 8.8 | 12.7 to 14.6 |
| 7 | C_NTEXT_5, C_NCURE_1, C_NCURE_11, C_NMIX_22, C_NMIX_21, C_NHARD_7 + _12 | 11.0 | 14.5 to 16.5 |
| 8 | C_WCURE_3, C_WCURE_4, C_NCURE_12, C_NHARD_1 + _18, C_NHARD_17 | 13.1 | 16.2 to 18.9 |
| 9 | C_NMIX_3, C_NMIX_4, C_NHARD_3 + _19, C_NMIX_7, C_NMIX_8 | 15.2 | 18.3 to 19.4 |

Moved against C: C_GETSUBDEF_2 to the front (free); C_NTEXT_3 behind C_WSCRIPT_4 (new thin row 007bab30); C_NCURE_7 behind C_NMIX_24 and C_WSCRIPT_3 behind C_NCURE_21 (names of homes).

## Do first
1. While D1 and D4 still work, start **four** agents, not six: C_GETSUBDEF_3, C_GETSUBDEF_2, C_NMIX_1, C_WCURE_16. Reading agents count in the six.
2. wt_cd2 is taken until about 22:30 (est.). Build C_GETSUBDEF_2 in wt_cb3. The 6b trial of C_NSOUND_2 needs wt_cd2 too.
3. Before every build: a Leaf line in every text (its lack cost C_NSOUND_1 a 36 min run; 8 funclet texts of C_NMIX_1 have none), flags against CATALOG.tsv, sha of all files against HEAD.
4. Hand agents of lane 4 need their own copy of `lanes/CD2/tree`: each build there moves it under them. Then the script changes of MACHINE.md.
5. After a landing: merge, move wt_census, check the census, only then build followers. Measured 2 to 8 min; no trial may run while it moves.
6. A built kit goes stale when a landing changes one of its files: gate it soon, build followers late.
7. Tests: C's rule stands (RULES.md). Name-only rows keep theirs, every other row needs its own. Plan with about 1,230 tests in 16 kits.
8. Joined kits only when all parts are clean and no header is open (C's rule); else each part alone.

## Unsure
- Hand time, test time and reading agents rest on three unfinished kits.
- C_COMPDELETE_1 is taken as free of C_GETSUBDEF_3, as C proposes; its 6b trial is still to come. C_NHEAD_4, C_NCURE_17, C_NCURE_21 and C_WSCRIPT_5 wait for it.
- C's schedule lets C_NENGINE and C_NHARD_17 wait for C_GETSUBDEF_2. By the 8 rows in its folder nothing is shared; C should confirm.
- Not tried: joined kits, a second trial place, six agents at once. Nothing was compiled. Free kits can still meet in step 6b.
