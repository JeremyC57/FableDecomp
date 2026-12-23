# Landing b_B_CALLERNAMES_4 (2026-12-23): LF, kit B_CALLERNAMES_4 B_CALLERNAMES_4

Prepared and gated by the agent (`pending/2026-12-20_b/B_CALLERNAMES_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00894ec0: LEAFEQ PASS (335 bytes, 18 relocations, map 1 lines)
    leaf equality 008ac5d0: LEAFEQ PASS (129 bytes, 2 relocations, map 1 lines)
    leaf equality 00a37800: LEAFEQ PASS (66 bytes, 1 relocations, map 1 lines)
    leaf equality 00a37940: LEAFEQ PASS (117 bytes, 2 relocations, map 3 lines)
    leaf equality 00a37b50: LEAFEQ PASS (101 bytes, 3 relocations, map 2 lines)
    leaf equality 00cbfb7d: LEAFEQ PASS (74778 bytes, 4602 relocations, map 2 lines)
    [step 7b] 22:36:26 +1335s
    owner link: 80 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 22:36:29 +1338s
    moves 47 expected 47
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 22:36:42 +1351s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:36:42 +1351s
    [step end] 22:36:42 +1351s
    steps (s): 0=10 0b=48 0e=1 1=13 1e=0 1b=1 2=5 2b=2 3=1 3d=91 3b=18 4=121 4c=1 4d=0 4b=13 4w=1 4p=0 5=154 6=12 6b=759 7=0 7c=5 7d=78 7b=3 8=13 9=0 10=0 total=1351
    KIT_B_CALLERNAMES_4_GATES_PASS
