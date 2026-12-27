# Landing c_C_LOCALDETAIL_1 (2026-12-27): LF, kit C_LOCALDETAIL_1 C_LOCALDETAIL_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_LOCALDETAIL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 22:45:42 +79s
    SELECTION_CHANGE summary: 8 rows measured, 8 unchanged, 0 changed, 0 not measured
    leaf equality 00b98da0: LEAFEQ PASS (51 bytes, 1 relocations, map 1 lines)
    leaf equality 00b991d0: LEAFEQ PASS (295 bytes, 7 relocations, map 1 lines)
    leaf equality 00bf9bc0: LEAFEQ PASS (254 bytes, 0 relocations, map 1 lines)
    leaf equality 00bf9cc0: LEAFEQ PASS (240 bytes, 4 relocations, map 4 lines)
    leaf equality 00bfaba0: LEAFEQ PASS (205 bytes, 5 relocations, map 3 lines)
    [step 7b] 22:45:46 +83s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 22:45:47 +84s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:45:58 +95s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:45:58 +95s
    [step end] 22:45:58 +95s
    steps (s): 0=12 0b=7 0e=1 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=6 3b=3 4=13 4c=0 4d=0 4b=3 4w=0 4p=0 5=10 6=3 6b=10 7=0 7c=1 7d=4 7b=1 8=11 9=0 10=0 total=95
    KIT_C_LOCALDETAIL_1_GATES_PASS
