# Landing ne_NE3_SLOT_2 (2026-12-22): LF, kit NE3_SLOT_2 NE3_SLOT_2

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_SLOT_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0077c860: LEAFEQ PASS (5 bytes, 0 relocations, map 1 lines)
    leaf equality 007d7c30: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    leaf equality 007da0a0: LEAFEQ PASS (1 bytes, 0 relocations, map 1 lines)
    leaf equality 009d3b70: LEAFEQ PASS (27 bytes, 2 relocations, map 2 lines)
    leaf equality 00aa5a60: LEAFEQ PASS (83 bytes, 4 relocations, map 2 lines)
    leaf equality 00aa71f0: LEAFEQ PASS (27 bytes, 2 relocations, map 1 lines)
    leaf equality 00aa7210: LEAFEQ PASS (27 bytes, 2 relocations, map 1 lines)
    [step 7b] 18:27:00 +245s
    owner link: 23 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=14; LNK2005 symbols or definers gained 0
    [step 8] 18:27:02 +247s
    moves 25 expected 25
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:27:16 +261s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:27:16 +261s
    [step end] 18:27:16 +261s
    steps (s): 0=14 0b=14 0e=1 1=5 1e=1 1b=0 2=1 3=1 3d=44 3b=7 4=29 4c=1 4b=23 4w=0 4p=0 5=41 6=3 6b=47 7=0 7c=6 7d=7 7b=2 8=14 9=0 10=0 total=261
    KIT_NE3_SLOT_2_GATES_PASS
