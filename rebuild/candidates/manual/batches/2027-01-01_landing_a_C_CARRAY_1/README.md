# Landing a_C_CARRAY_1 (2027-01-01): LF, kit C_CARRAY_1 C_CARRAY_1

Prepared and gated by the agent (`pending/2027-01-01_a/C_CARRAY_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 13:33:17 +792s
    [step 7d] 13:33:18 +793s
    SELECTION_CHANGE summary: 3 rows measured, 3 unchanged, 0 changed, 0 not measured
    leaf equality 00afcc30: LEAFEQ PASS (5274 bytes, 126 relocations, map 1 lines)
    leaf equality 00b03ca0: LEAFEQ PASS (6468 bytes, 177 relocations, map 1 lines)
    leaf equality 00b1f200: LEAFEQ PASS (3195 bytes, 96 relocations, map 1 lines)
    [step 7b] 13:33:21 +796s
    owner link: 3 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 13:33:22 +797s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:33:36 +811s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:33:36 +811s
    [step end] 13:33:36 +811s
    steps (s): 0=18 0b=13 0e=1 1=5 1e=0 1b=1 2=1 2b=2 3=1 3d=1 3b=1 4=16 4c=1 4d=0 4b=710 4w=0 4p=0 5=11 6=0 6b=9 7=0 7c=1 7d=3 7b=1 8=14 9=0 10=0 total=811
    KIT_C_CARRAY_1_GATES_PASS
