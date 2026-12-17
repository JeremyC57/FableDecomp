# Landing p3_P5C_CVA_1 (2026-12-17): PLAN5, kit P5C_CVA_1 P5C_CVA_1

Prepared and gated by the agent (`pending/2026-12-15_plan3/P5C_CVA_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0121a460: OBJEQ_RENAME PASS (1 map lines, 23 sections, 29 symbols)
    rename equality 0121a4f0: OBJEQ_RENAME PASS (1 map lines, 23 sections, 29 symbols)
    rename equality 0121a580: OBJEQ_RENAME PASS (1 map lines, 23 sections, 29 symbols)
    [step 7d] 18:39:12 +59s
    leaf equality 01228d00: LEAFEQ PASS (54 bytes, 5 relocations, map 2 lines)
    leaf equality 01228d40: LEAFEQ PASS (54 bytes, 5 relocations, map 2 lines)
    leaf equality 01228d80: LEAFEQ PASS (54 bytes, 5 relocations, map 2 lines)
    [step 7b] 18:39:13 +60s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 18:39:14 +61s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:39:25 +72s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:39:25 +72s
    [step end] 18:39:25 +72s
    steps (s): 0=10 0b=2 0e=1 1=3 1e=0 1b=0 2=1 3=1 3d=6 3b=3 4=7 4b=0 4w=0 4p=0 5=18 6=0 6b=4 7=0 7c=2 7d=1 7b=1 8=11 9=0 10=0 total=72
    KIT_P5C_CVA_1_GATES_PASS
