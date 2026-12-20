# Landing lf_LF8_COMPARE_B (2026-12-20): LF, kit LF8_COMPARE_B LF8_COMPARE_B

Prepared and gated by the agent (`pending/2026-12-20_lf8/LF8_COMPARE_B/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 05:22:29 +44s
    leaf equality 004af670: LEAFEQ PASS (84 bytes, 2 relocations, map 2 lines)
    leaf equality 004af740: LEAFEQ PASS (89 bytes, 1 relocations, map 2 lines)
    leaf equality 004affa0: LEAFEQ PASS (131 bytes, 6 relocations, map 2 lines)
    leaf equality 004b0030: LEAFEQ PASS (131 bytes, 6 relocations, map 2 lines)
    leaf equality 004b2490: LEAFEQ PASS (119 bytes, 3 relocations, map 2 lines)
    leaf equality 004b3900: LEAFEQ PASS (95 bytes, 2 relocations, map 2 lines)
    [step 7b] 05:22:32 +47s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 05:22:32 +47s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:22:43 +58s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:22:43 +58s
    [step end] 05:22:43 +58s
    steps (s): 0=10 0b=2 0e=1 1=2 1e=1 1b=0 2=1 3=0 3d=1 3b=0 4=7 4b=0 4w=1 4p=0 5=12 6=1 6b=4 7=0 7c=0 7d=3 7b=0 8=11 9=0 10=0 total=58
    KIT_LF8_COMPARE_B_GATES_PASS
