# Landing b_B_SHARED_1 (2026-12-23): LF, kit B_SHARED_1 B_SHARED_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_SHARED_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b84200: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    leaf equality 00b96a10: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 00b982b0: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    leaf equality 00b98800: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00b98890: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00bd9010: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00bd90c0: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    [step 7b] 20:21:11 +465s
    owner link: 77 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=33; LNK2005 symbols or definers gained 0
    [step 8] 20:21:12 +466s
    moves 74 expected 74
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:21:27 +481s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:21:27 +481s
    [step end] 20:21:27 +481s
    steps (s): 0=15 0b=27 0e=1 1=11 1e=0 1b=1 2=3 2b=2 3=1 3d=50 3b=27 4=48 4c=1 4d=0 4b=2 4w=0 4p=0 5=130 6=5 6b=103 7=0 7c=5 7d=32 7b=1 8=15 9=0 10=0 total=481
    KIT_B_SHARED_1_GATES_PASS
