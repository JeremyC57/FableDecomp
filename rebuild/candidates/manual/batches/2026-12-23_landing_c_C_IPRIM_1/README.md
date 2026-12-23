# Landing c_C_IPRIM_1 (2026-12-23): LF, kit C_IPRIM_1 C_IPRIM_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_IPRIM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00be21f0: LEAFEQ PASS (105 bytes, 2 relocations, map 1 lines)
    leaf equality 00be24d0: LEAFEQ PASS (54 bytes, 0 relocations, map 1 lines)
    leaf equality 00be2540: LEAFEQ PASS (56 bytes, 0 relocations, map 1 lines)
    leaf equality 00be25d0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00be25f0: LEAFEQ PASS (42 bytes, 3 relocations, map 1 lines)
    leaf equality 00bebc50: LEAFEQ PASS (77 bytes, 3 relocations, map 1 lines)
    [step 7b] 20:39:25 +367s
    owner link: 42 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=10; LNK2005 symbols or definers gained 0
    [step 8] 20:39:27 +369s
    moves 23 expected 23
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 15
    [step 9] 20:39:45 +387s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:39:45 +387s
    [step end] 20:39:45 +387s
    steps (s): 0=15 0b=21 0e=1 1=9 1e=1 1b=0 2=2 2b=2 3=1 3d=11 3b=11 4=57 4c=1 4d=0 4b=13 4w=1 4p=0 5=111 6=42 6b=33 7=0 7c=5 7d=29 7b=2 8=18 9=0 10=0 total=387
    KIT_C_IPRIM_1_GATES_PASS
