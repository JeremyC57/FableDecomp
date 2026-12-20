# Landing lf_LF5_AISTATE_1 (2026-12-20): LF, kit LF5_AISTATE_1 LF5_AISTATE_1

Prepared and gated by the agent (`pending/2026-12-20_lf5/LF5_AISTATE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 03:16:21 +128s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:16:21 +128s
    [step 7d] 03:16:21 +128s
    leaf equality 008302c0: LEAFEQ PASS (11 bytes, 1 relocations, map 2 lines)
    leaf equality 008302d0: LEAFEQ PASS (11 bytes, 1 relocations, map 2 lines)
    leaf equality 008302e0: LEAFEQ PASS (11 bytes, 1 relocations, map 2 lines)
    [step 7b] 03:16:25 +132s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 03:16:25 +132s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:16:37 +144s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:16:37 +144s
    [step end] 03:16:37 +144s
    steps (s): 0=10 0b=3 0e=1 1=2 1e=1 1b=0 2=2 3=0 3d=6 3b=7 4=6 4b=33 4w=0 4p=0 5=6 6=0 6b=50 7=0 7c=0 7d=4 7b=0 8=12 9=0 10=0 total=144
    KIT_LF5_AISTATE_1_GATES_PASS
