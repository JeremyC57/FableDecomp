# Landing c_C_PRIMHANDLE_1 (2026-12-25): LF, kit C_PRIMHANDLE_1 C_PRIMHANDLE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PRIMHANDLE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    HOME_CHANGE 0041be50 NODUPLICATES -> ANY, as measured (A's MAY list (2d932040ab): inline constructor of engine/CEnginePrimitiveHandle.h; Fable.exe has it inline in 0x0041B800 and 56 more rows, no reference to the address)
    HOME_CHANGE 0041c4a0 NODUPLICATES -> ANY, as measured (A's MAY list (2d932040ab): inline destructor of engine/CEnginePrimitiveHandle.h; Fable.exe has it inline in 54 rows, no reference to the address)
    leaf equality 0041be50: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 0041c4a0: LEAFEQ PASS (93 bytes, 2 relocations, map 1 lines)
    leaf equality 0041c500: LEAFEQ PASS (114 bytes, 3 relocations, map 1 lines)
    leaf equality 005bb32e: LEAFEQ PASS (24 bytes, 2 relocations, map 1 lines)
    leaf equality 005bb9e4: LEAFEQ PASS (22 bytes, 2 relocations, map 1 lines)
    [step 7b] 03:12:22 +142s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 03:12:24 +144s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:12:38 +158s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:12:38 +158s
    [step end] 03:12:38 +158s
    steps (s): 0=15 0b=2 0e=1 1=2 1e=1 1b=0 2=2 2b=2 3=1 3d=1 3b=1 4=7 4c=1 4d=0 4b=0 4w=0 4p=0 5=7 6=5 6b=91 7=0 7c=1 7d=2 7b=2 8=14 9=0 10=0 total=158
    KIT_C_PRIMHANDLE_1_GATES_PASS
