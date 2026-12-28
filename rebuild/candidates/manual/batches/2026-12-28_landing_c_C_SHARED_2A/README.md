# Landing c_C_SHARED_2A (2026-12-28): LF, kit C_SHARED_2A C_SHARED_2A

Prepared and gated by the agent (`pending/2026-12-23_c/C_SHARED_2A/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0070ba00: LEAFEQ PASS (77 bytes, 3 relocations, map 2 lines)
    leaf equality 0070ba50: LEAFEQ PASS (25 bytes, 2 relocations, map 2 lines)
    leaf equality 0070ba70: LEAFEQ PASS (25 bytes, 2 relocations, map 2 lines)
    leaf equality 0070bd30: LEAFEQ PASS (44 bytes, 2 relocations, map 1 lines)
    leaf equality 0070e710: LEAFEQ PASS (416 bytes, 19 relocations, map 1 lines)
    leaf equality 0070ec30: LEAFEQ PASS (224 bytes, 11 relocations, map 4 lines)
    leaf equality 009ac870: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 12:16:02 +194s
    owner link: 17 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 12:16:03 +195s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:16:15 +207s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:16:15 +207s
    [step end] 12:16:15 +207s
    steps (s): 0=11 0b=7 0e=0 1=5 1e=0 1b=1 2=2 2b=2 3=1 3d=28 3b=10 4=20 4c=1 4d=0 4b=13 4w=1 4p=0 5=30 6=11 6b=43 7=0 7c=0 7d=7 7b=1 8=12 9=0 10=0 total=207
    KIT_C_SHARED_2A_GATES_PASS
