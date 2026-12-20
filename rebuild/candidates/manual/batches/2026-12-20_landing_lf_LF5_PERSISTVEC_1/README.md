# Landing lf_LF5_PERSISTVEC_1 (2026-12-20): LF, kit LF5_PERSISTVEC_1 LF5_PERSISTVEC_1

Prepared and gated by the agent (`pending/2026-12-20_lf5/LF5_PERSISTVEC_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00614420: LEAFEQ PASS (12 bytes, 0 relocations, map 1 lines)
    leaf equality 00614430: LEAFEQ PASS (30 bytes, 1 relocations, map 1 lines)
    leaf equality 00614450: LEAFEQ PASS (49 bytes, 3 relocations, map 1 lines)
    leaf equality 006144b0: LEAFEQ PASS (12 bytes, 0 relocations, map 1 lines)
    leaf equality 00615e10: LEAFEQ PASS (85 bytes, 1 relocations, map 2 lines)
    leaf equality 0074cd90: LEAFEQ PASS (12 bytes, 0 relocations, map 1 lines)
    leaf equality 007b4010: LEAFEQ PASS (12 bytes, 0 relocations, map 1 lines)
    [step 7b] 02:41:31 +410s
    owner link: 17 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=12; LNK2005 symbols or definers gained 0
    [step 8] 02:41:32 +412s
    moves 19 expected 19
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:41:43 +423s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:41:43 +423s
    [step end] 02:41:43 +423s
    steps (s): 0=12 0b=10 0e=1 1=3 1e=1 1b=0 2=1 3=1 3d=200 3b=15 4=23 4b=19 4w=0 4p=0 5=38 6=1 6b=70 7=0 7c=3 7d=11 7b=2 8=11 9=0 10=0 total=423
    KIT_LF5_PERSISTVEC_1_GATES_PASS
