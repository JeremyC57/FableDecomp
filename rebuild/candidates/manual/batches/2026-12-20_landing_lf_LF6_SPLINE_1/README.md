# Landing lf_LF6_SPLINE_1 (2026-12-20): LF, kit LF6_SPLINE_1 LF6_SPLINE_1

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_SPLINE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 08:27:42 +4450s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 08:27:42 +4450s
    [step 7d] 08:27:42 +4450s
    leaf equality 00b22ee0: LEAFEQ PASS (69 bytes, 4 relocations, map 1 lines)
    leaf equality 00b231e0: LEAFEQ PASS (82 bytes, 5 relocations, map 1 lines)
    leaf equality 00b23240: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    [step 7b] 08:27:44 +4452s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 08:27:45 +4453s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:27:55 +4463s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:27:55 +4463s
    [step end] 08:27:55 +4463s
    steps (s): 0=11 0b=1 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=11 3b=2 4=9 4b=0 4w=0 4p=0 5=6 6=0 6b=4404 7=0 7c=0 7d=2 7b=1 8=10 9=0 10=0 total=4463
    KIT_LF6_SPLINE_1_GATES_PASS
