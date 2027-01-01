# Landing a_C_USED_5 (2027-01-01): LF, kit C_USED_5 C_USED_5

Prepared and gated by the agent (`pending/2027-01-01_a/C_USED_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 20:29:24 +67s
    SELECTION_CHANGE summary: 6 rows measured, 6 unchanged, 0 changed, 0 not measured
    leaf equality 0059d270: LEAFEQ PASS (1002 bytes, 63 relocations, map 1 lines)
    leaf equality 0059ed42: LEAFEQ PASS (1474 bytes, 84 relocations, map 1 lines)
    leaf equality 0059fee3: LEAFEQ PASS (1556 bytes, 90 relocations, map 1 lines)
    leaf equality 005eeff2: LEAFEQ PASS (5619 bytes, 353 relocations, map 3 lines)
    leaf equality 00803d60: LEAFEQ PASS (699 bytes, 17 relocations, map 3 lines)
    [step 7b] 20:29:28 +71s
    owner link: 6 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=6; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 20:29:28 +71s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:29:38 +81s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:29:38 +81s
    [step end] 20:29:38 +81s
    steps (s): 0=9 0b=3 0e=1 1=3 1e=1 1b=0 2=1 2b=1 3=1 3d=1 3b=0 4=12 4c=0 4d=0 4b=0 4w=0 4p=0 5=15 6=5 6b=12 7=0 7c=2 7d=4 7b=0 8=10 9=0 10=0 total=81
    KIT_C_USED_5_GATES_PASS
