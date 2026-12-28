# Landing c_C_CONSOLE_1 (2026-12-28): LF, kit C_CONSOLE_1 C_CONSOLE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CONSOLE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009eac80: LEAFEQ PASS (143 bytes, 0 relocations, map 1 lines)
    leaf equality 009eaf80: LEAFEQ PASS (107 bytes, 3 relocations, map 2 lines)
    leaf equality 009eb220: LEAFEQ PASS (59 bytes, 3 relocations, map 2 lines)
    leaf equality 009eb260: LEAFEQ PASS (94 bytes, 6 relocations, map 2 lines)
    leaf equality 009eb430: LEAFEQ PASS (345 bytes, 28 relocations, map 2 lines)
    leaf equality 009eea10: LEAFEQ PASS (61 bytes, 3 relocations, map 1 lines)
    leaf equality 009eed20: LEAFEQ PASS (112 bytes, 2 relocations, map 1 lines)
    [step 7b] 00:41:55 +120s
    owner link: 13 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 00:41:56 +121s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:42:08 +133s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:42:08 +133s
    [step end] 00:42:08 +133s
    steps (s): 0=16 0b=5 0e=1 1=5 1e=1 1b=0 2=1 2b=2 3=1 3d=11 3b=4 4=13 4c=0 4d=0 4b=3 4w=0 4p=0 5=15 6=2 6b=34 7=0 7c=1 7d=4 7b=1 8=12 9=0 10=0 total=133
    KIT_C_CONSOLE_1_GATES_PASS
