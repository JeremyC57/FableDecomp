# Landing lf_LF3_MESHLIST_1 (2026-12-19): LF, kit LF3_MESHLIST_1 LF3_MESHLIST_1

Prepared and gated by the agent (`pending/2026-12-19_lf3/LF3_MESHLIST_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 06:55:23 +60s
    [step 7d] 06:55:24 +61s
    leaf equality 00abc370: LEAFEQ PASS (20 bytes, 0 relocations, map 1 lines)
    leaf equality 00abc420: LEAFEQ PASS (20 bytes, 0 relocations, map 1 lines)
    leaf equality 00ac4080: LEAFEQ PASS (20 bytes, 0 relocations, map 1 lines)
    leaf equality 00ac40a0: LEAFEQ PASS (20 bytes, 0 relocations, map 1 lines)
    [step 7b] 06:55:26 +63s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 06:55:27 +64s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:55:38 +75s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:55:38 +75s
    [step end] 06:55:38 +75s
    steps (s): 0=9 0b=2 0e=0 1=3 1e=0 1b=1 2=1 3=0 3d=5 3b=2 4=7 4b=3 4w=0 4p=0 5=7 6=0 6b=19 7=0 7c=1 7d=2 7b=1 8=11 9=0 10=0 total=75
    KIT_LF3_MESHLIST_1_GATES_PASS
