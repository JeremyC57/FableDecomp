# Landing lf_LF5_PERSISTVEC_2 (2026-12-20): LF, kit LF5_PERSISTVEC_2 LF5_PERSISTVEC_2

Prepared and gated by the agent (`pending/2026-12-20_lf5/LF5_PERSISTVEC_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 04:11:26 +166s
    [step 7d] 04:11:26 +166s
    leaf equality 0049b860: LEAFEQ PASS (101 bytes, 5 relocations, map 1 lines)
    leaf equality 005c0e41: LEAFEQ PASS (64 bytes, 2 relocations, map 1 lines)
    leaf equality 005c20d8: LEAFEQ PASS (64 bytes, 2 relocations, map 1 lines)
    leaf equality 00614000: LEAFEQ PASS (120 bytes, 4 relocations, map 2 lines)
    leaf equality 006d4aa0: LEAFEQ PASS (145 bytes, 8 relocations, map 1 lines)
    [step 7b] 04:11:30 +170s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 04:11:31 +171s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:11:42 +182s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:11:42 +182s
    [step end] 04:11:42 +182s
    steps (s): 0=11 0b=4 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=28 3b=5 4=9 4b=32 4w=0 4p=0 5=11 6=0 6b=59 7=0 7c=0 7d=4 7b=1 8=11 9=0 10=0 total=182
    KIT_LF5_PERSISTVEC_2_GATES_PASS
