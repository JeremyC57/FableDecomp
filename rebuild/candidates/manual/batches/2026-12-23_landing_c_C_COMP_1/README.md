# Landing c_C_COMP_1 (2026-12-23): LF, kit C_COMP_1 C_COMP_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_COMP_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b870a0: LEAFEQ PASS (266 bytes, 16 relocations, map 1 lines)
    leaf equality 00b88ed0: LEAFEQ PASS (123 bytes, 6 relocations, map 3 lines)
    leaf equality 00b8da80: LEAFEQ PASS (344 bytes, 20 relocations, map 1 lines)
    leaf equality 00b8dbe0: LEAFEQ PASS (225 bytes, 2 relocations, map 3 lines)
    leaf equality 00b8faa0: LEAFEQ PASS (48 bytes, 4 relocations, map 1 lines)
    leaf equality 00b8fb50: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 00b8fb60: LEAFEQ PASS (48 bytes, 3 relocations, map 1 lines)
    [step 7b] 18:30:18 +300s
    owner link: 39 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=5; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=15; LNK2005 symbols or definers gained 0
    [step 8] 18:30:19 +301s
    moves 18 expected 18
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:30:33 +315s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 18:30:33 +315s
    [step end] 18:30:33 +315s
    steps (s): 0=15 0b=15 0e=1 1=5 1e=1 1b=0 2=2 2b=2 3=1 3d=7 3b=7 4=31 4c=1 4d=0 4b=21 4w=0 4p=0 5=82 6=35 6b=58 7=0 7c=3 7d=12 7b=1 8=14 9=0 10=0 total=315
    KIT_C_COMP_1_GATES_PASS
