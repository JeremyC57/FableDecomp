# Second research round of C: work in progress

One folder per reader. **Safety copies: nothing here is ready to build or land.** A line READY in a PLAN.tsv is the reader's own word. Main checks a sample first, and the used copies of every line are compared with the full scan of reader R5.

| Folder | Subject | State |
|---|---|---|
| R1 | sound library, GameCODA names (SDK_NAMES.tsv) | running |
| R2 | constructors with two names, function families | paused 2026-12-24 07:50 UTC; 1,312 lines: 486 READY (all on hold), 15 COMPILED, 62 NOEDIT, 1 HAND, 748 OPEN. Patches fit 56cd0826ed, not tried on the present head; dbl_006558ce and dbl_0077bd70 have an old form |
| R3 | strings, combat, containers | running |
| R4 | things, creatures, bank files | paused 2026-12-24 07:50 UTC; 1,520 rows: 679 READY (on hold), 51 COMPILED, 117 NOEDIT, 673 HAND, of which many had tool passes only. READY was compiled on 4fad79fee0; patches start from that text. 30 rows wait for engine/CScriptThing.h (R5) |
| R5 | used copies that differ from Fable.exe | full scan running |
| match | which reader has which row | done |
