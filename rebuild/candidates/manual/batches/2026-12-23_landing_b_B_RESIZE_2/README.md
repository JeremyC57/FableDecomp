# Landing b_B_RESIZE_2 (2026-12-23): LF, kit B_RESIZE_2 B_RESIZE_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_RESIZE_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00502460: LEAFEQ PASS (152 bytes, 1 relocations, map 2 lines)
    leaf equality 00506f30: LEAFEQ PASS (314 bytes, 7 relocations, map 2 lines)
    leaf equality 00507650: LEAFEQ PASS (875 bytes, 37 relocations, map 1 lines)
    leaf equality 00507c30: LEAFEQ PASS (7661 bytes, 534 relocations, map 2 lines)
    leaf equality 0051be20: LEAFEQ PASS (147 bytes, 9 relocations, map 2 lines)
    leaf equality 00a97a50: LEAFEQ PASS (85 bytes, 2 relocations, map 2 lines)
    leaf equality 00abd280: LEAFEQ PASS (308 bytes, 4 relocations, map 2 lines)
    [step 7b] 09:57:01 +274s
    owner link: 24 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 09:57:03 +276s
    moves 23 expected 23
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:57:19 +292s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:57:19 +292s
    [step end] 09:57:19 +292s
    steps (s): 0=12 0b=9 0e=1 1=7 1e=0 1b=1 2=2 2b=3 3=1 3d=29 3b=17 4=33 4c=0 4d=1 4b=31 4w=0 4p=0 5=49 6=16 6b=48 7=0 7c=1 7d=13 7b=2 8=16 9=0 10=0 total=292
    KIT_B_RESIZE_2_GATES_PASS
