# Landing c_C_PSCTAB_1 (2026-12-27): LF, kit C_PSCTAB_1 C_PSCTAB_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PSCTAB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00af8a70: LEAFEQ PASS (43 bytes, 4 relocations, map 1 lines)
    leaf equality 00afbbd0: LEAFEQ PASS (272 bytes, 6 relocations, map 1 lines)
    leaf equality 00afe5a0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00b017f0: LEAFEQ PASS (272 bytes, 6 relocations, map 1 lines)
    leaf equality 00b05ad0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00b09360: LEAFEQ PASS (321 bytes, 7 relocations, map 1 lines)
    leaf equality 00b0a140: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 15:23:36 +299s
    owner link: 33 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 15:23:37 +300s
    moves 33 expected 33
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 15:23:49 +312s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:23:50 +313s
    [step end] 15:23:50 +313s
    steps (s): 0=17 0b=7 0e=1 1=5 1e=1 1b=0 2=2 2b=2 3=1 3d=58 3b=10 4=22 4c=1 4d=0 4b=42 4w=0 4p=0 5=43 6=24 6b=48 7=1 7c=2 7d=11 7b=1 8=12 9=1 10=0 total=313
    KIT_C_PSCTAB_1_GATES_PASS
