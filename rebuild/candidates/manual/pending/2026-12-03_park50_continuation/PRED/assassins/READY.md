# READY (P50PRED, 2026-12-03 ~03:20Z): unit assassins (0x00D05A60 / 0x00D06130 NEW + 4 landed co-rows re-sourced)

Land with land_all: rows/ + tests/ (with tests/00/d0/ for the co-row tests' relative include) + HEADERS_assassins.diff
(add-only: 232 added, 0 removed; engine/CQ_BanditCampBossBattleScript.h and engine/CIsThingAlive.h). The new rows are in CATALOG.tsv
and FLAGS.tsv (no flags). The four co-rows 0x00D05910 / 0x00D059B0 / 0x00D05FE0 / 0x00D06080 replace their HEAD sources and tests.
Every gate passed at HEAD d126d2b44d; see README.md.
- vland: RM / MATCH, ns and strict.
- Tests PASS, and 3 header mutants FAIL.
- name_gate PASS, purity genuine.
- pk: 0 NEQ.
- Definer link: 2 duplicates at HEAD, 0 with the unit.
- Tracker: H equals BASE_latest; H -> U gives 4 moves to agree_pdb, 0 splits.
Ruling applied: R-P50HELD-2 / R-LINKORDER-1 debt for ??_GCScriptGameResourceObjectScriptedThingBase. The four conditions are in
README.md, the booking is DEBT.tsv, and it is recorded as RT-P50PRED-4 in PRED/RULINGS_TAKEN.md.
Table: TABLE_CHANGES.tsv has 2 new vtable pairs, recorded by landing. Expected tracker moves: EXPECTED_MOVES.tsv.
Coverage: +2 rows (2 x 1,400 bytes).
Locks: P50PRED holds 00d05a60, 00d06130, 00d05910, 00d059b0, 00d05fe0 and 00d06080; release them at landing.
