# Landing p3_P4B_R24A (2026-12-18): PLAN5, kit P4B_R24A P4B_R24A

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4B_R24A/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00655180: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    [step 7d] 06:58:21 +433s
    leaf equality 0064a450: LEAFEQ PASS (153 bytes, 3 relocations, map 2 lines)
    leaf equality 00656b1b: LEAFEQ PASS (135 bytes, 3 relocations, map 2 lines)
    leaf equality 00931010: LEAFEQ PASS (485 bytes, 36 relocations, map 3 lines)
    leaf equality 00966930: LEAFEQ PASS (349 bytes, 27 relocations, map 2 lines)
    leaf equality 00968e00: LEAFEQ PASS (407 bytes, 24 relocations, map 6 lines)
    [step 7b] 06:58:23 +435s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 06:58:23 +435s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:58:33 +445s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:58:33 +445s
    [step end] 06:58:33 +445s
    steps (s): 0=9 0b=3 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=156 3b=4 4=10 4b=16 4w=0 4p=0 5=15 6=6 6b=207 7=0 7c=2 7d=2 7b=0 8=10 9=0 10=0 total=445
    KIT_P4B_R24A_GATES_PASS
