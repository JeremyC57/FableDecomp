# Landing ne_E2_COPY_1 (2026-12-23): LF, kit E2_COPY_1 E2_COPY_1

Prepared and gated by the agent (`pending/2026-12-22_ne/E2_COPY_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 008732d0: LEAFEQ PASS (124 bytes, 7 relocations, map 1 lines)
    leaf equality 0087b770: LEAFEQ PASS (108 bytes, 4 relocations, map 1 lines)
    leaf equality 00887380: LEAFEQ PASS (49 bytes, 1 relocations, map 1 lines)
    leaf equality 008ab380: LEAFEQ PASS (78 bytes, 2 relocations, map 1 lines)
    leaf equality 008ebe90: LEAFEQ PASS (78 bytes, 2 relocations, map 1 lines)
    leaf equality 00938070: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 0094b3a0: LEAFEQ PASS (78 bytes, 2 relocations, map 1 lines)
    [step 7b] 16:20:22 +243s
    owner link: 30 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 16:20:24 +245s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 16:20:53 +274s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:20:53 +274s
    [step end] 16:20:53 +274s
    steps (s): 0=26 0b=19 0e=1 1=9 1e=1 1b=1 2=3 2b=3 3=1 3d=1 3b=0 4=38 4c=1 4d=0 4b=0 4w=1 4p=0 5=88 6=3 6b=16 7=0 7c=1 7d=27 7b=2 8=29 9=0 10=0 total=274
    KIT_E2_COPY_1_GATES_PASS
