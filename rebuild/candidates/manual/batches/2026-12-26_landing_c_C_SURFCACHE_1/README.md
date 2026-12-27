# Landing c_C_SURFCACHE_1 (2026-12-26): LF, kit C_SURFCACHE_1 C_SURFCACHE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_SURFCACHE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009ffb50: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 009ffb80: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00a00600: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 00a00620: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00b2c400: LEAFEQ PASS (91 bytes, 4 relocations, map 1 lines)
    leaf equality 00b2d9f0: LEAFEQ PASS (807 bytes, 25 relocations, map 1 lines)
    leaf equality 00b2ee00: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 10:29:40 +136s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=7; LNK2005 symbols or definers gained 0
    [step 8] 10:29:41 +137s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:29:53 +149s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:29:53 +149s
    [step end] 10:29:53 +149s
    steps (s): 0=17 0b=4 0e=0 1=4 1e=1 1b=0 2=1 2b=2 3=1 3d=9 3b=3 4=12 4c=1 4d=0 4b=9 4w=0 4p=0 5=14 6=8 6b=46 7=0 7c=0 7d=4 7b=1 8=12 9=0 10=0 total=149
    KIT_C_SURFCACHE_1_GATES_PASS
