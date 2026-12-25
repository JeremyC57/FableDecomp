# Landing c_C_MAPCTOR_1 (2026-12-25): LF, kit C_MAPCTOR_1 C_MAPCTOR_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_MAPCTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0051ce40: LEAFEQ PASS (17 bytes, 0 relocations, map 1 lines)
    leaf equality 0051d1e0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 0062ee80: LEAFEQ PASS (161 bytes, 2 relocations, map 1 lines)
    leaf equality 00738dc0: LEAFEQ PASS (161 bytes, 2 relocations, map 1 lines)
    leaf equality 007808b0: LEAFEQ PASS (923 bytes, 38 relocations, map 1 lines)
    leaf equality 009f9160: LEAFEQ PASS (242 bytes, 10 relocations, map 1 lines)
    leaf equality 00b420f0: LEAFEQ PASS (662 bytes, 19 relocations, map 1 lines)
    [step 7b] 02:09:58 +427s
    owner link: 61 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 02:10:00 +429s
    moves 43 expected 43
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:10:17 +446s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:10:17 +446s
    [step end] 02:10:17 +446s
    steps (s): 0=23 0b=14 0e=1 1=8 1e=0 1b=1 2=3 2b=3 3=1 3d=13 3b=27 4=33 4c=1 4d=0 4b=6 4w=0 4p=0 5=100 6=31 6b=133 7=0 7c=3 7d=25 7b=2 8=17 9=0 10=0 total=446
    KIT_C_MAPCTOR_1_GATES_PASS
