# Agent DEF62: notes (2026-12-09)

Brief: rebuild/candidates/manual/pending/2026-12-06_alloc_factories/BRIEF_DEF62.md (PRIORITY def62, then beh71).
FABLE_ROOT $W = $S/w23/wt_T1B2 (read-only). That worktree is still pre-bind668 (main d8ec75b989). For insn and clothenum, the tracker and pk
checks were also run against the main checkout, through a read-only symlink sandbox (tools/trkrunm.sh, tools/trkm.py, tools/mkafterm.py,
shimm/git).

## Runs: 19 rows landed in 5 batches, in landing order (main: batches/2026-12-09_landing_def62_*)
| # | run | rows | state | tables | moves |
|---|---|---|---|---|---|
| 1 | vec | 4 (0x0085D6C0 / 0x0085E6C0 / 0x0085DC30 / 0x0085DBD0) | landed | 4 del / 4 add, 4 CompilerFlags `/O2 /Oy /W3 /Gr` | 5 -> agree_std |
| 2 | iterp2 | 1 (0x005B1AFD, F61-3 / F62-2 pragma placement) | landed | none | none |
| 3 | bind668 | 4 (0x0078E820 / 0x00793D20 / 0x0096C2E0 / 0x0091EB60) | landed (d8ec75b989) | 1 del (line 24648); T3 nf303 0x00668B60 | 00668b60 split_fixable -> agree_pdb |
| 4 | insn | 8 (0x00C13A80 / 0x00C13AA0 / 0x00C14080 / 0x00C14270 / 0x00C14560 / 0x00C14630 / 0x00C27130 / 0x00C26CD0) | landed on resend (the first attempt was reverted; README "Resend") | 14 del / 12 add; 4 DESCRIPTIVE_NAMES lines | 4 split_unknown -> agree_descriptive |
| 5 | clothenum | 2 (0x00DA6240 / 0x00E7B970) | landed | none | none |

## Held / not reached
- HELD.tsv: clothenum 0x00DA6740 / 0x00E33B00 (T3 nf328 debt lines). The insn hold is cleared.
- The first insn attempt saw 0 tracker moves; that is unexplained. land_check's lander stage only compares counts after land_scripted has written
  the tables, so the count mismatch did not skip the table write. 0 moves in total means the post after.json equalled its base. Both of my
  simulations (worktree and main) showed the 4 moves, and the resend landed with exactly those 4 (agree_descriptive).
- Not reached (context): nb1 (the 8 nB1 script Alloc families, 0x00EE90A0 +7), the ~21 CModeHoverBase rows, 0x00743DB0, 0x008E3720 and the
  beh66..beh60 lines. Their plans are unchanged from pending/2026-12-09_beh70_held/AGENT_DEBT.tsv. For nb1, the cheapest
  first family is 0x00EEC390: it already sits on engine/CExpression_StealScript.h.
- Left alone, as the brief says: RN61-1, H61-2, RN69-4 (0x00743250 / 0x00743B10) and 0x00739E20.

## Root files
- RULINGS_NEEDED: RN62-1 (answered and accepted, 2026-12-09).
- FLAGS: F62-1 .. F62-6.
- DESCRIPTIVE_NAMES: 4 lines (insn).
- FOLD_LIST_ADDS / NAME_FIXES / HEADER_REQUESTS / R522_7 / DEBT: empty.
- There are no header changes in any run.
