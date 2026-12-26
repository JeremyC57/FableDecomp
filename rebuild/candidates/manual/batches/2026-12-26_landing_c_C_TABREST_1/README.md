# Landing c_C_TABREST_1 (2026-12-26): LF, kit C_TABREST_1 C_TABREST_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_TABREST_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00cd3f00: LEAFEQ PASS (55 bytes, 6 relocations, map 1 lines)
    leaf equality 00cd4330: LEAFEQ PASS (43 bytes, 4 relocations, map 1 lines)
    leaf equality 00f36c60: LEAFEQ PASS (34 bytes, 3 relocations, map 2 lines)
    leaf equality 00f36c90: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00f36ca0: LEAFEQ PASS (17 bytes, 0 relocations, map 1 lines)
    leaf equality 00f36cc0: LEAFEQ PASS (43 bytes, 1 relocations, map 2 lines)
    leaf equality 00f36cf0: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    [step 7b] 13:41:55 +134s
    owner link: 15 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 13:41:55 +134s
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:42:07 +146s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:42:07 +146s
    [step end] 13:42:07 +146s
    steps (s): 0=10 0b=4 0e=1 1=2 1e=0 1b=1 2=1 2b=2 3=1 3d=7 3b=3 4=11 4c=1 4d=0 4b=35 4w=0 4p=0 5=16 6=12 6b=20 7=0 7c=1 7d=5 7b=0 8=12 9=0 10=0 total=146
    KIT_C_TABREST_1_GATES_PASS
