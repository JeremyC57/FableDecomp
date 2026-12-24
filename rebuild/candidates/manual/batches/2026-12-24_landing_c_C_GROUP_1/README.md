# Landing c_C_GROUP_1 (2026-12-24): LF, kit C_GROUP_1 C_GROUP_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_GROUP_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 19:37:10 +115s
    SELECTION_CHANGE summary: 9 rows measured, 9 unchanged, 0 changed, 0 not measured
    leaf equality 00812e20: LEAFEQ PASS (144 bytes, 3 relocations, map 2 lines)
    leaf equality 00812eb0: LEAFEQ PASS (97 bytes, 1 relocations, map 2 lines)
    leaf equality 00812f70: LEAFEQ PASS (72 bytes, 1 relocations, map 2 lines)
    leaf equality 00813100: LEAFEQ PASS (122 bytes, 3 relocations, map 3 lines)
    leaf equality 009347b0: LEAFEQ PASS (180 bytes, 7 relocations, map 4 lines)
    [step 7b] 19:37:15 +120s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:37:16 +121s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:37:29 +134s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:37:29 +134s
    [step end] 19:37:29 +134s
    steps (s): 0=15 0b=5 0e=0 1=4 1e=1 1b=0 2=2 2b=2 3=1 3d=8 3b=12 4=17 4c=1 4d=0 4b=0 4w=0 4p=0 5=27 6=1 6b=13 7=0 7c=5 7d=5 7b=1 8=13 9=0 10=0 total=134
    KIT_C_GROUP_1_GATES_PASS
