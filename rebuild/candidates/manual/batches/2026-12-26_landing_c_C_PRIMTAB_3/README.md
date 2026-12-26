# Landing c_C_PRIMTAB_3 (2026-12-26): LF, kit C_PRIMTAB_3 C_PRIMTAB_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_PRIMTAB_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bd96f0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00bd9710: LEAFEQ PASS (264 bytes, 15 relocations, map 1 lines)
    leaf equality 00bd9830: LEAFEQ PASS (226 bytes, 14 relocations, map 1 lines)
    leaf equality 00bd9920: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00bd9940: LEAFEQ PASS (237 bytes, 15 relocations, map 1 lines)
    leaf equality 00bd9a40: LEAFEQ PASS (43 bytes, 3 relocations, map 3 lines)
    leaf equality 00bd9a70: LEAFEQ PASS (43 bytes, 3 relocations, map 3 lines)
    [step 7b] 02:44:38 +367s
    owner link: 58 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=41; LNK2005 symbols or definers gained 0
    [step 8] 02:44:39 +368s
    moves 34 expected 34
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:44:52 +381s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:44:52 +381s
    [step end] 02:44:52 +381s
    steps (s): 0=12 0b=9 0e=1 1=5 1e=1 1b=0 2=2 2b=2 3=1 3d=62 3b=13 4=46 4c=1 4d=0 4b=9 4w=0 4p=0 5=83 6=56 6b=33 7=1 7c=2 7d=27 7b=1 8=13 9=0 10=0 total=381
    KIT_C_PRIMTAB_3_GATES_PASS
