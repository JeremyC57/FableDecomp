# Landing p3_P4A_R11B5 (2026-12-17): PLAN4, kit P4A_R11B5 P4A_R11B5

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4A_R11B5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b12ef0: LEAFEQ PASS (741 bytes, 39 relocations, map 2 lines)
    leaf equality 00b163e0: LEAFEQ PASS (40 bytes, 1 relocations, map 2 lines)
    leaf equality 00b16f60: LEAFEQ PASS (194 bytes, 2 relocations, map 2 lines)
    leaf equality 00b17f70: LEAFEQ PASS (170 bytes, 9 relocations, map 2 lines)
    leaf equality 00b18950: LEAFEQ PASS (402 bytes, 26 relocations, map 2 lines)
    leaf equality 00bfa0f0: LEAFEQ PASS (418 bytes, 4 relocations, map 2 lines)
    [step 7b] 02:05:59 +897s
    owner link: 19 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 02:06:00 +898s
    moves 19 expected 19
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 02:06:10 +908s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:06:10 +908s
    [step end] 02:06:10 +908s
    steps (s): 0=9 0b=4 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=333 3b=0 4=16 4b=0 4w=0 4p=0 5=42 6=7 6b=473 7=0 7c=0 7d=6 7b=1 8=10 9=0 10=0 total=908
    KIT_P4A_R11B5_GATES_PASS
