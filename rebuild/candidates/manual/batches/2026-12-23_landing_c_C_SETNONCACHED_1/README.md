# Landing c_C_SETNONCACHED_1 (2026-12-23): LF, kit C_SETNONCACHED_1 C_SETNONCACHED_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_SETNONCACHED_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a42b80: LEAFEQ PASS (118 bytes, 7 relocations, map 3 lines)
    leaf equality 00b2b820: LEAFEQ PASS (233 bytes, 7 relocations, map 1 lines)
    leaf equality 00b2cb40: LEAFEQ PASS (1637 bytes, 67 relocations, map 2 lines)
    leaf equality 00b3ecc0: LEAFEQ PASS (27 bytes, 3 relocations, map 3 lines)
    leaf equality 00b423f0: LEAFEQ PASS (223 bytes, 7 relocations, map 2 lines)
    leaf equality 00b43320: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00b44440: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 21:43:09 +165s
    owner link: 13 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 21:43:10 +166s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:43:26 +182s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:43:26 +182s
    [step end] 21:43:26 +182s
    steps (s): 0=11 0b=5 0e=1 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=11 3b=8 4=16 4c=0 4d=0 4b=36 4w=0 4p=0 5=25 6=12 6b=22 7=0 7c=1 7d=7 7b=1 8=16 9=0 10=0 total=182
    KIT_C_SETNONCACHED_1_GATES_PASS
