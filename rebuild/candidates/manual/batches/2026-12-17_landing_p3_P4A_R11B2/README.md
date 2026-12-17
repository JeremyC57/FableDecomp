# Landing p3_P4A_R11B2 (2026-12-17): PLAN4, kit P4A_R11B2 P4A_R11B2

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4A_R11B2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 007f8b60: LEAFEQ PASS (67 bytes, 3 relocations, map 2 lines)
    leaf equality 00812370: LEAFEQ PASS (53 bytes, 3 relocations, map 2 lines)
    leaf equality 0082d080: LEAFEQ PASS (41 bytes, 2 relocations, map 2 lines)
    leaf equality 009fdcb0: LEAFEQ PASS (226 bytes, 7 relocations, map 2 lines)
    leaf equality 00af9310: LEAFEQ PASS (250 bytes, 0 relocations, map 2 lines)
    leaf equality 00bfa8a0: LEAFEQ PASS (114 bytes, 3 relocations, map 2 lines)
    [step 7b] 01:23:23 +921s
    owner link: 17 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:23:24 +922s
    moves 18 expected 18
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 4
    [step 9] 01:23:35 +933s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:23:35 +933s
    [step end] 01:23:35 +933s
    steps (s): 0=13 0b=4 0e=0 1=4 1e=1 1b=0 2=2 3=0 3d=412 3b=2 4=15 4b=0 4w=0 4p=0 5=43 6=2 6b=417 7=0 7c=0 7d=5 7b=1 8=11 9=0 10=0 total=933
    KIT_P4A_R11B2_GATES_PASS
