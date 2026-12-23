# Landing b_B_CALLERNAMES_2 (2026-12-23): LF, kit B_CALLERNAMES_2 B_CALLERNAMES_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_CALLERNAMES_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c322e0: LEAFEQ PASS (385 bytes, 35 relocations, map 5 lines)
    leaf equality 00c32470: LEAFEQ PASS (49 bytes, 1 relocations, map 2 lines)
    leaf equality 00c324b0: LEAFEQ PASS (49 bytes, 1 relocations, map 2 lines)
    leaf equality 00c32cd0: LEAFEQ PASS (562 bytes, 51 relocations, map 6 lines)
    leaf equality 00cbba60: LEAFEQ PASS (104 bytes, 3 relocations, map 3 lines)
    leaf equality 00cbc470: LEAFEQ PASS (264 bytes, 3 relocations, map 2 lines)
    leaf equality 00cbcfc0: LEAFEQ PASS (303 bytes, 5 relocations, map 4 lines)
    [step 7b] 16:12:17 +1227s
    owner link: 84 new owner objects + 5 definers: rc=145 LNK2005/LNK1169 lines=23; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=25; LNK2005 symbols or definers gained 0
    [step 8] 16:12:24 +1234s
    moves 54 expected 54
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 16:12:55 +1265s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:12:55 +1265s
    [step end] 16:12:56 +1266s
    steps (s): 0=28 0b=53 0e=2 1=29 1e=0 1b=1 2=3 2b=2 3=1 3d=86 3b=64 4=134 4c=1 4d=1 4b=6 4w=0 4p=0 5=429 6=34 6b=246 7=0 7c=17 7d=89 7b=7 8=31 9=0 10=1 total=1266
    KIT_B_CALLERNAMES_2_GATES_PASS
