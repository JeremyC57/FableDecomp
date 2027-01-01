# Landing a_C_USED_3A (2027-01-01): LF, kit C_USED_3A C_USED_3A

Prepared and gated by the agent (`pending/2027-01-01_a/C_USED_3A/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b812f0: LEAFEQ PASS (343 bytes, 7 relocations, map 1 lines)
    leaf equality 00b814b0: LEAFEQ PASS (397 bytes, 8 relocations, map 1 lines)
    leaf equality 00b81640: LEAFEQ PASS (397 bytes, 8 relocations, map 1 lines)
    leaf equality 00b94540: LEAFEQ PASS (664 bytes, 14 relocations, map 1 lines)
    leaf equality 00bd3070: LEAFEQ PASS (11288 bytes, 343 relocations, map 1 lines)
    leaf equality 0087e5c0: LEAFEQ PASS (43 bytes, 3 relocations, map 1 lines)
    [step 7b] 18:25:01 +276s
    owner link: 43 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=11; LNK2005 symbols or definers gained 0
    [step 8] 18:25:02 +277s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 6
    [step 9] 18:25:12 +287s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:25:12 +287s
    [step end] 18:25:12 +287s
    steps (s): 0=9 0b=19 0e=1 1=7 1e=1 1b=0 2=2 2b=2 3=1 3d=1 3b=1 4=56 4c=1 4d=0 4b=0 4w=0 4p=0 5=97 6=16 6b=38 7=0 7c=1 7d=22 7b=1 8=10 9=0 10=0 total=287
    KIT_C_USED_3A_GATES_PASS
