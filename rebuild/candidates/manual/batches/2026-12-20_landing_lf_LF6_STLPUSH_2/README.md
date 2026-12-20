# Landing lf_LF6_STLPUSH_2 (2026-12-20): LF, kit LF6_STLPUSH_2 LF6_STLPUSH_2

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_STLPUSH_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0066c4d0: LEAFEQ PASS (50 bytes, 1 relocations, map 2 lines)
    leaf equality 00841820: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    leaf equality 00841a70: LEAFEQ PASS (50 bytes, 1 relocations, map 2 lines)
    leaf equality 00a17190: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    leaf equality 00a17270: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    leaf equality 00a17400: LEAFEQ PASS (50 bytes, 1 relocations, map 2 lines)
    leaf equality 00a17440: LEAFEQ PASS (50 bytes, 1 relocations, map 2 lines)
    [step 7b] 09:40:54 +303s
    owner link: 11 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:40:54 +303s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:41:03 +312s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:41:03 +312s
    [step end] 09:41:03 +312s
    steps (s): 0=9 0b=4 0e=0 1=4 1e=1 1b=0 2=1 3=1 3d=8 3b=14 4=6 4b=0 4w=0 4p=0 5=18 6=0 6b=231 7=1 7c=0 7d=5 7b=0 8=9 9=0 10=0 total=312
    KIT_LF6_STLPUSH_2_GATES_PASS
