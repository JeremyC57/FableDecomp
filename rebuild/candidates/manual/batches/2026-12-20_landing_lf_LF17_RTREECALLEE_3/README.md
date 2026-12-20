# Landing lf_LF17_RTREECALLEE_3 (2026-12-20): LF, kit LF17_RTREECALLEE_3 LF17_RTREECALLEE_3

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF17_RTREECALLEE_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:55:11 +301s
    [step 7d] 21:55:12 +302s
    leaf equality 0071f8f0: LEAFEQ PASS (59 bytes, 3 relocations, map 1 lines)
    leaf equality 007208e0: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00720e80: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 007223d0: LEAFEQ PASS (204 bytes, 11 relocations, map 2 lines)
    [step 7b] 21:55:15 +305s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 21:55:16 +306s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:55:28 +318s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:55:28 +318s
    [step end] 21:55:28 +318s
    steps (s): 0=10 0b=2 0e=1 1=2 1e=0 1b=0 2=2 3=0 3d=16 3b=4 4=10 4b=0 4w=0 4p=0 5=9 6=2 6b=243 7=0 7c=1 7d=3 7b=1 8=12 9=0 10=0 total=318
    KIT_LF17_RTREECALLEE_3_GATES_PASS
