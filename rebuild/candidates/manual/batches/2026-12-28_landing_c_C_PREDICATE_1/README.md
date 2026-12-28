# Landing c_C_PREDICATE_1 (2026-12-28): LF, kit C_PREDICATE_1 C_PREDICATE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PREDICATE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00ef2030: LEAFEQ PASS (4 bytes, 0 relocations, map 1 lines)
    leaf equality 00ef2050: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00ef5840: LEAFEQ PASS (727 bytes, 43 relocations, map 1 lines)
    leaf equality 00ef5ff0: LEAFEQ PASS (3265 bytes, 182 relocations, map 1 lines)
    leaf equality 00ef6f40: LEAFEQ PASS (85 bytes, 8 relocations, map 1 lines)
    leaf equality 00ef6fe0: LEAFEQ PASS (52 bytes, 4 relocations, map 1 lines)
    leaf equality 00ef7060: LEAFEQ PASS (78 bytes, 7 relocations, map 1 lines)
    [step 7b] 11:59:25 +177s
    owner link: 17 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 11:59:26 +178s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:59:39 +191s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:59:39 +191s
    [step end] 11:59:39 +191s
    steps (s): 0=18 0b=8 0e=1 1=6 1e=1 1b=0 2=1 2b=3 3=1 3d=1 3b=1 4=29 4c=1 4d=0 4b=3 4w=0 4p=0 5=24 6=31 6b=38 7=0 7c=2 7d=7 7b=1 8=13 9=0 10=0 total=191
    KIT_C_PREDICATE_1_GATES_PASS
