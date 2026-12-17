# Landing p3_P4A_MIX15 (2026-12-17): PLAN5, kit P4A_MIX15 P4A_MIX15

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4A_MIX15/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b06060: LEAFEQ PASS (576 bytes, 38 relocations, map 2 lines)
    leaf equality 008d4740: LEAFEQ PASS (90 bytes, 6 relocations, map 2 lines)
    leaf equality 008d4720: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 008ed2b0: LEAFEQ PASS (183 bytes, 8 relocations, map 2 lines)
    leaf equality 0074e240: LEAFEQ PASS (58 bytes, 3 relocations, map 2 lines)
    leaf equality 00750010: LEAFEQ PASS (50 bytes, 3 relocations, map 2 lines)
    [step 7b] 12:12:57 +263s
    owner link: 11 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:12:58 +264s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 12:13:07 +273s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:13:07 +273s
    [step end] 12:13:07 +273s
    steps (s): 0=8 0b=4 0e=0 1=3 1e=0 1b=0 2=2 3=1 3d=76 3b=7 4=10 4b=2 4w=0 4p=0 5=18 6=5 6b=122 7=0 7c=0 7d=4 7b=1 8=9 9=0 10=0 total=273
    KIT_P4A_MIX15_GATES_PASS
