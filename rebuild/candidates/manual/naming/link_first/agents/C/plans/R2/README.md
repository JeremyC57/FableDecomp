# Second research round of C: work in progress

One folder per reader. **Safety copies: nothing here is ready to build or land.** A line READY in a PLAN.tsv is the reader's own word. Main checks a sample first, and the used copies of every line are compared with the full scan of reader R5.

| Folder | Subject | State |
|---|---|---|
| R1 | sound library, GameCODA names (SDK_NAMES.tsv) | paused 2026-12-24 09:33 UTC; 1,853 lines: 1,291 COMPILED (none READY: used copies, class tables, tests and includers not checked on the present text; 1,019 rows of its kits need one more compile), 542 NOEDIT, 4 HAND, 16 OPEN. 34 kit drafts, all behind the six drafts of NE4 (A) and C_LIBPK_1, see BLOCKING_FILES.tsv. In patches R1_OWN_1 and R1_SDK_1 quoted bytes are left out: those hunks need the original text |
| R2 | constructors with two names, function families | running again since the scan; 1,312 lines: 486 READY (all on hold), 15 COMPILED, 62 NOEDIT, 1 HAND, 748 OPEN. Patches fit 56cd0826ed, not tried on the present head; dbl_006558ce and dbl_0077bd70 have an old form |
| R3 | strings, combat, containers | paused 2026-12-24 09:25 UTC; 1,382 lines by the last result: 772 READY (33 of them with a new differing copy go back to HAND), 186 without an edit, 236 HAND, 188 OPEN (153 not worked). Read STATE.md and NOTE_FROM_MAIN.md |
| R4 | things, creatures, bank files | running again since the scan; 1,520 rows: 679 READY (on hold), 51 COMPILED, 117 NOEDIT, 673 HAND, of which many had tool passes only. READY was compiled on 4fad79fee0; patches start from that text. 30 rows wait for engine/CScriptThing.h (R5) |
| R5 | used copies that differ from Fable.exe | paused 2026-12-24 09:25 UTC. Full scan done (USED_COPIES/). First proposal PROPOSAL_004ab170 (260 rows) goes to builder CB3; the rest in STATE.md |
| match | which reader has which row | done |
