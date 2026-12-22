# Landing lf_LF22_RBDEBT_1 (2026-12-22): LF, kit LF22_RBDEBT_1 LF22_RBDEBT_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF22_RBDEBT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00619d50: LEAFEQ PASS (180 bytes, 3 relocations, map 3 lines)
    leaf equality 006effe0: LEAFEQ PASS (79 bytes, 0 relocations, map 1 lines)
    leaf equality 006f2a40: LEAFEQ PASS (180 bytes, 3 relocations, map 3 lines)
    leaf equality 006f51f0: LEAFEQ PASS (79 bytes, 0 relocations, map 1 lines)
    leaf equality 006f5400: LEAFEQ PASS (180 bytes, 3 relocations, map 3 lines)
    leaf equality 0083aea0: LEAFEQ PASS (79 bytes, 0 relocations, map 1 lines)
    [step 7b] 05:52:02 +471s
    owner link: 11 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 05:52:03 +472s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 11
    [step 9] 05:52:14 +483s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:52:15 +484s
    [step end] 05:52:15 +484s
    steps (s): 0=11 0b=6 0e=1 1=2 1e=1 1b=0 2=2 3=0 3d=5 3b=16 4=12 4b=0 4w=0 4p=0 5=31 6=0 6b=373 7=0 7c=1 7d=9 7b=1 8=11 9=1 10=0 total=484
    KIT_LF22_RBDEBT_1_GATES_PASS
