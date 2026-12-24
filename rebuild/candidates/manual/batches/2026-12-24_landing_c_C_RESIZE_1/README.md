# Landing c_C_RESIZE_1 (2026-12-24): LF, kit C_RESIZE_1 C_RESIZE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_RESIZE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00769c70: LEAFEQ PASS (64 bytes, 1 relocations, map 2 lines)
    leaf equality 0076aae0: LEAFEQ PASS (105 bytes, 2 relocations, map 3 lines)
    leaf equality 0076aec0: LEAFEQ PASS (79 bytes, 1 relocations, map 2 lines)
    leaf equality 0076be30: LEAFEQ PASS (210 bytes, 3 relocations, map 3 lines)
    leaf equality 0076c000: LEAFEQ PASS (115 bytes, 4 relocations, map 4 lines)
    leaf equality 00abea40: LEAFEQ PASS (59 bytes, 0 relocations, map 1 lines)
    leaf equality 00ac41d0: LEAFEQ PASS (79 bytes, 2 relocations, map 3 lines)
    [step 7b] 10:03:01 +179s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:03:02 +180s
    moves 17 expected 17
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:03:16 +194s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:03:16 +194s
    [step end] 10:03:16 +194s
    steps (s): 0=11 0b=6 0e=1 1=3 1e=0 1b=1 2=2 2b=2 3=1 3d=36 3b=12 4=12 4c=0 4d=0 4b=29 4w=1 4p=0 5=17 6=0 6b=38 7=0 7c=1 7d=5 7b=1 8=14 9=0 10=0 total=194
    KIT_C_RESIZE_1_GATES_PASS
