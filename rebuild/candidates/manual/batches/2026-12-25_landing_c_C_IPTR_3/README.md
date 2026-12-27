# Landing c_C_IPTR_3 (2026-12-25): LF, kit C_IPTR_3 C_IPTR_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_IPTR_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00867990: LEAFEQ PASS (42 bytes, 2 relocations, map 1 lines)
    leaf equality 00868330: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00868500: LEAFEQ PASS (47 bytes, 3 relocations, map 1 lines)
    leaf equality 00883a30: LEAFEQ PASS (33 bytes, 3 relocations, map 2 lines)
    leaf equality 008840b0: LEAFEQ PASS (31 bytes, 3 relocations, map 2 lines)
    leaf equality 008f5490: LEAFEQ PASS (321 bytes, 20 relocations, map 1 lines)
    leaf equality 0097fbe0: LEAFEQ PASS (691 bytes, 32 relocations, map 2 lines)
    [step 7b] 20:06:41 +163s
    owner link: 23 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 20:06:42 +164s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:06:59 +181s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:06:59 +181s
    [step end] 20:06:59 +181s
    steps (s): 0=15 0b=5 0e=1 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=15 3b=3 4=26 4c=1 4d=0 4b=0 4w=0 4p=0 5=33 6=24 6b=20 7=0 7c=1 7d=9 7b=1 8=17 9=0 10=0 total=181
    KIT_C_IPTR_3_GATES_PASS
