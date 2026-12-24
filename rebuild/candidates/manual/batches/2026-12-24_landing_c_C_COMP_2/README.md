# Landing c_C_COMP_2 (2026-12-24): LF, kit C_COMP_2 C_COMP_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_COMP_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b52250: LEAFEQ PASS (1472 bytes, 70 relocations, map 1 lines)
    leaf equality 00b564e0: LEAFEQ PASS (22 bytes, 3 relocations, map 1 lines)
    leaf equality 00b621a0: LEAFEQ PASS (660 bytes, 24 relocations, map 1 lines)
    leaf equality 00b66e70: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00b86c00: LEAFEQ PASS (1181 bytes, 37 relocations, map 1 lines)
    leaf equality 00b8d780: LEAFEQ PASS (767 bytes, 29 relocations, map 1 lines)
    [step 7b] 00:50:34 +399s
    owner link: 18 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=7; LNK2005 symbols or definers gained 0
    [step 8] 00:50:36 +401s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 00:50:52 +417s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:50:52 +417s
    [step end] 00:50:52 +417s
    steps (s): 0=13 0b=20 0e=1 1=7 1e=1 1b=1 2=2 2b=2 3=1 3d=17 3b=3 4=47 4c=1 4d=0 4b=4 4w=0 4p=0 5=73 6=21 6b=165 7=0 7c=11 7d=8 7b=2 8=16 9=0 10=0 total=417
    KIT_C_COMP_2_GATES_PASS
