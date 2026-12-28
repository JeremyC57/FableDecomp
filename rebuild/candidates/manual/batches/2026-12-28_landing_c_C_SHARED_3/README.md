# Landing c_C_SHARED_3 (2026-12-28): LF, kit C_SHARED_3 C_SHARED_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_SHARED_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 14 rows measured, 6 unchanged, 8 changed, 0 not measured
    leaf equality 005b198d: LEAFEQ PASS (17 bytes, 1 relocations, map 2 lines)
    leaf equality 005b199e: LEAFEQ PASS (17 bytes, 1 relocations, map 2 lines)
    leaf equality 005b19af: LEAFEQ PASS (17 bytes, 1 relocations, map 2 lines)
    leaf equality 005b19c0: LEAFEQ PASS (17 bytes, 1 relocations, map 2 lines)
    leaf equality 007119c0: LEAFEQ PASS (74 bytes, 2 relocations, map 1 lines)
    leaf equality 00711e30: LEAFEQ PASS (82 bytes, 3 relocations, map 2 lines)
    [step 7b] 21:11:53 +453s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:11:54 +454s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:12:06 +466s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:12:07 +467s
    [step end] 21:12:07 +467s
    steps (s): 0=14 0b=3 0e=1 1=4 1e=0 1b=1 2=2 2b=3 3=1 3d=218 3b=6 4=12 4c=1 4d=0 4b=0 4w=0 4p=0 5=17 6=2 6b=162 7=0 7c=2 7d=3 7b=1 8=12 9=1 10=0 total=467
    KIT_C_SHARED_3_GATES_PASS
