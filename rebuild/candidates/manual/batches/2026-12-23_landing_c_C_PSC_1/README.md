# Landing c_C_PSC_1 (2026-12-23): LF, kit C_PSC_1 C_PSC_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PSC_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b0ca90: LEAFEQ PASS (60 bytes, 6 relocations, map 1 lines)
    leaf equality 00b0f990: LEAFEQ PASS (81 bytes, 7 relocations, map 1 lines)
    leaf equality 00b103f0: LEAFEQ PASS (1463 bytes, 76 relocations, map 1 lines)
    leaf equality 00b15b20: LEAFEQ PASS (48 bytes, 4 relocations, map 3 lines)
    leaf equality 00b16eb0: LEAFEQ PASS (175 bytes, 2 relocations, map 1 lines)
    leaf equality 00b17930: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00b18060: LEAFEQ PASS (170 bytes, 2 relocations, map 1 lines)
    [step 7b] 21:28:42 +301s
    owner link: 51 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 21:28:43 +302s
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:28:58 +317s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:28:58 +317s
    [step end] 21:28:58 +317s
    steps (s): 0=10 0b=17 0e=1 1=2 1e=1 1b=0 2=2 2b=3 3=1 3d=5 3b=7 4=30 4c=1 4d=0 4b=4 4w=0 4p=0 5=107 6=17 6b=69 7=0 7c=16 7d=7 7b=1 8=15 9=0 10=0 total=317
    KIT_C_PSC_1_GATES_PASS
