# Landing lf_LF10_PERSISTVEC_3 (2026-12-20): LF, kit LF10_PERSISTVEC_3 LF10_PERSISTVEC_3

Prepared and gated by the agent (`pending/2026-12-20_lf10/LF10_PERSISTVEC_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00580159: LEAFEQ PASS (59 bytes, 1 relocations, map 2 lines)
    leaf equality 005cbe9d: LEAFEQ PASS (29 bytes, 1 relocations, map 2 lines)
    leaf equality 005cbeba: LEAFEQ PASS (29 bytes, 1 relocations, map 2 lines)
    leaf equality 006d3810: LEAFEQ PASS (101 bytes, 6 relocations, map 2 lines)
    leaf equality 006d4180: LEAFEQ PASS (101 bytes, 6 relocations, map 2 lines)
    leaf equality 0074cda0: LEAFEQ PASS (44 bytes, 1 relocations, map 2 lines)
    leaf equality 0074cdd0: LEAFEQ PASS (44 bytes, 1 relocations, map 2 lines)
    [step 7b] 08:54:43 +335s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 08:54:43 +335s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:54:52 +344s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:54:52 +344s
    [step end] 08:54:52 +344s
    steps (s): 0=9 0b=5 0e=0 1=2 1e=0 1b=0 2=1 3=1 3d=124 3b=15 4=14 4b=0 4w=0 4p=0 5=24 6=1 6b=131 7=0 7c=2 7d=5 7b=0 8=9 9=0 10=0 total=344
    KIT_LF10_PERSISTVEC_3_GATES_PASS
