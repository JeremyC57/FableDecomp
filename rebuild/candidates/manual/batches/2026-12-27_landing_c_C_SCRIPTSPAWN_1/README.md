# Landing c_C_SCRIPTSPAWN_1 (2026-12-27): LF, kit C_SCRIPTSPAWN_1 C_SCRIPTSPAWN_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_SCRIPTSPAWN_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00e38f80: LEAFEQ PASS (376 bytes, 25 relocations, map 6 lines)
    leaf equality 00f08a30: LEAFEQ PASS (507 bytes, 20 relocations, map 6 lines)
    leaf equality 00f08c30: LEAFEQ PASS (608 bytes, 28 relocations, map 7 lines)
    leaf equality 00f08e90: LEAFEQ PASS (961 bytes, 48 relocations, map 1 lines)
    leaf equality 00f28f90: LEAFEQ PASS (1388 bytes, 17 relocations, map 1 lines)
    leaf equality 00f344c0: LEAFEQ PASS (39 bytes, 2 relocations, map 3 lines)
    [step 7b] 13:00:35 +150s
    owner link: 10 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 13:00:36 +151s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 13:00:50 +165s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:00:50 +165s
    [step end] 13:00:50 +165s
    steps (s): 0=13 0b=6 0e=1 1=5 1e=0 1b=1 2=1 2b=1 3=1 3d=34 3b=6 4=13 4c=1 4d=0 4b=13 4w=1 4p=0 5=17 6=14 6b=16 7=0 7c=0 7d=5 7b=1 8=14 9=0 10=0 total=165
    KIT_C_SCRIPTSPAWN_1_GATES_PASS
