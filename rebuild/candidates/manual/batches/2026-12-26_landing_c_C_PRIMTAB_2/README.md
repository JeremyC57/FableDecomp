# Landing c_C_PRIMTAB_2 (2026-12-26): LF, kit C_PRIMTAB_2 C_PRIMTAB_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_PRIMTAB_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bb5040: LEAFEQ PASS (4824 bytes, 222 relocations, map 1 lines)
    leaf equality 00bb6710: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00bb6730: LEAFEQ PASS (537 bytes, 18 relocations, map 1 lines)
    leaf equality 00bc7e90: LEAFEQ PASS (210 bytes, 14 relocations, map 1 lines)
    leaf equality 00bc99e0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00bce070: LEAFEQ PASS (232 bytes, 11 relocations, map 2 lines)
    leaf equality 00bce630: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 04:39:18 +283s
    owner link: 33 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=24; LNK2005 symbols or definers gained 0
    [step 8] 04:39:18 +283s
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:39:32 +297s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:39:32 +297s
    [step end] 04:39:32 +297s
    steps (s): 0=13 0b=9 0e=1 1=6 1e=0 1b=0 2=2 2b=3 3=1 3d=7 3b=6 4=43 4c=0 4d=1 4b=5 4w=0 4p=0 5=62 6=51 6b=51 7=0 7c=1 7d=20 7b=0 8=14 9=0 10=0 total=297
    KIT_C_PRIMTAB_2_GATES_PASS
