# Landing c_C_PGUIDEF_1 (2026-12-27): LF, kit C_PGUIDEF_1 C_PGUIDEF_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PGUIDEF_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00651b04: LEAFEQ PASS (5126 bytes, 159 relocations, map 1 lines)
    leaf equality 00891ad0: LEAFEQ PASS (73 bytes, 2 relocations, map 3 lines)
    leaf equality 00891fa0: LEAFEQ PASS (72 bytes, 4 relocations, map 3 lines)
    leaf equality 0089b110: LEAFEQ PASS (248 bytes, 12 relocations, map 2 lines)
    leaf equality 0121a360: LEAFEQ PASS (12 bytes, 2 relocations, map 1 lines)
    leaf equality 01228b70: LEAFEQ PASS (40 bytes, 2 relocations, map 2 lines)
    [step 7b] 15:38:58 +473s
    owner link: 85 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=25; LNK2005 symbols or definers gained 0
    [step 8] 15:39:00 +475s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 7
    [step 9] 15:39:17 +492s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 15:39:17 +492s
    [step end] 15:39:17 +492s
    steps (s): 0=10 0b=34 0e=1 1=5 1e=0 1b=0 2=3 2b=2 3=1 3d=18 3b=3 4=87 4c=1 4d=0 4b=12 4w=0 4p=0 5=145 6=9 6b=96 7=0 7c=27 7d=18 7b=2 8=17 9=0 10=0 total=492
    KIT_C_PGUIDEF_1_GATES_PASS
