# Landing lf_LF7_COMPARE_2 (2026-12-20): LF, kit LF7_COMPARE_2 LF7_COMPARE_2

Prepared and gated by the agent (`pending/2026-12-20_lf7/LF7_COMPARE_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 04:13:11 +33s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 04:13:11 +33s
    [step 7d] 04:13:11 +33s
    leaf equality 008d04e0: LEAFEQ PASS (299 bytes, 10 relocations, map 2 lines)
    leaf equality 008d0730: LEAFEQ PASS (233 bytes, 9 relocations, map 2 lines)
    leaf equality 008d29c0: LEAFEQ PASS (484 bytes, 14 relocations, map 2 lines)
    [step 7b] 04:13:13 +35s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 04:13:14 +36s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:13:25 +47s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:13:25 +47s
    [step end] 04:13:25 +47s
    steps (s): 0=10 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=1 3d=0 3b=0 4=6 4b=0 4w=0 4p=0 5=6 6=0 6b=4 7=0 7c=0 7d=2 7b=1 8=11 9=0 10=0 total=47
    KIT_LF7_COMPARE_2_GATES_PASS
