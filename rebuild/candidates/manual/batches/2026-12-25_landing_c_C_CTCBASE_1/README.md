# Landing c_C_CTCBASE_1 (2026-12-25): LF, kit C_CTCBASE_1 C_CTCBASE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CTCBASE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 03:20:24 +292s
    SELECTION_CHANGE summary: 5 rows measured, 5 unchanged, 0 changed, 0 not measured
    leaf equality 004df14b: LEAFEQ PASS (91 bytes, 6 relocations, map 1 lines)
    leaf equality 004e160c: LEAFEQ PASS (278 bytes, 6 relocations, map 2 lines)
    leaf equality 00731bf0: LEAFEQ PASS (169 bytes, 7 relocations, map 2 lines)
    leaf equality 00731d40: LEAFEQ PASS (108 bytes, 5 relocations, map 1 lines)
    leaf equality 00731db0: LEAFEQ PASS (98 bytes, 5 relocations, map 1 lines)
    [step 7b] 03:20:28 +296s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:20:29 +297s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:20:43 +311s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:20:43 +311s
    [step end] 03:20:43 +311s
    steps (s): 0=14 0b=3 0e=1 1=3 1e=0 1b=1 2=1 2b=1 3=1 3d=85 3b=1 4=9 4c=1 4d=0 4b=134 4w=0 4p=0 5=8 6=6 6b=21 7=0 7c=1 7d=4 7b=1 8=14 9=0 10=0 total=311
    KIT_C_CTCBASE_1_GATES_PASS
