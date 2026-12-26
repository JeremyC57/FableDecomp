# Landing c_C_WORLDTAB_1 (2026-12-26): LF, kit C_WORLDTAB_1 C_WORLDTAB_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_WORLDTAB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 6 rows measured, 5 unchanged, 1 changed, 0 not measured
    leaf equality 0049c920: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    leaf equality 0049e220: LEAFEQ PASS (67 bytes, 2 relocations, map 1 lines)
    leaf equality 004a67d0: LEAFEQ PASS (727 bytes, 12 relocations, map 1 lines)
    leaf equality 004a6ab0: LEAFEQ PASS (886 bytes, 36 relocations, map 3 lines)
    leaf equality 004ae8a0: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 004ae8d0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 20:00:35 +184s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 20:00:36 +185s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:00:49 +198s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:00:49 +198s
    [step end] 20:00:49 +198s
    steps (s): 0=17 0b=4 0e=0 1=4 1e=0 1b=0 2=2 2b=1 3=1 3d=10 3b=2 4=14 4c=0 4d=0 4b=35 4w=0 4p=0 5=15 6=6 6b=67 7=0 7c=1 7d=5 7b=1 8=13 9=0 10=0 total=198
    KIT_C_WORLDTAB_1_GATES_PASS
