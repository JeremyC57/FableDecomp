# Landing c_C_SHARED_1B (2026-12-28): LF, kit C_SHARED_1B C_SHARED_1B

Prepared and gated by the agent (`pending/2026-12-23_c/C_SHARED_1B/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c6e1d0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c6ecb0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00cd2ccc: LEAFEQ PASS (28 bytes, 2 relocations, map 2 lines)
    leaf equality 00cdbd00: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00ea5130: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00ecca10: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 06:40:17 +264s
    owner link: 44 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=22; LNK2005 symbols or definers gained 0
    [step 8] 06:40:19 +266s
    moves 42 expected 42
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 6
    [step 9] 06:40:31 +278s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:40:31 +278s
    [step end] 06:40:31 +278s
    steps (s): 0=12 0b=9 0e=1 1=10 1e=1 1b=0 2=4 2b=2 3=1 3d=30 3b=14 4=25 4c=1 4d=0 4b=11 4w=0 4p=0 5=53 6=13 6b=63 7=0 7c=1 7d=12 7b=2 8=12 9=0 10=0 total=278
    KIT_C_SHARED_1B_GATES_PASS
