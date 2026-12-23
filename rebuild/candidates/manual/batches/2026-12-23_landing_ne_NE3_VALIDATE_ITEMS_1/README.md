# Landing ne_NE3_VALIDATE_ITEMS_1 (2026-12-23): LF, kit NE3_VALIDATE_ITEMS_1 NE3_VALIDATE_ITEMS_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_VALIDATE_ITEMS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c10800: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 01211343: LEAFEQ PASS (--eh: leaf 98 bytes, 2 tied and 0 named sections, 70 bytes, 13 relocations, 6 map lines used)
    leaf equality 0121134b: LEAFEQ PASS (--eh: leaf 98 bytes, 2 tied and 0 named sections, 70 bytes, 13 relocations, 6 map lines used)
    leaf equality 0121138a: LEAFEQ PASS (--eh: leaf 228 bytes, 2 tied and 0 named sections, 102 bytes, 23 relocations, 3 map lines used)
    leaf equality 01211392: LEAFEQ PASS (--eh: leaf 228 bytes, 2 tied and 0 named sections, 102 bytes, 23 relocations, 3 map lines used)
    leaf equality 0121139a: LEAFEQ PASS (--eh: leaf 228 bytes, 2 tied and 0 named sections, 102 bytes, 23 relocations, 3 map lines used)
    leaf equality 012113a2: LEAFEQ PASS (--eh: leaf 228 bytes, 2 tied and 0 named sections, 102 bytes, 23 relocations, 3 map lines used)
    [step 7b] 10:30:56 +119s
    owner link: 24 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols or definers gained 0
    [step 8] 10:30:57 +120s
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:31:08 +131s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:31:08 +131s
    [step end] 10:31:08 +131s
    steps (s): 0=11 0b=6 0e=0 1=4 1e=0 1b=1 2=2 2b=1 3=1 3d=6 3b=5 4=14 4c=1 4d=0 4b=4 4w=0 4p=0 5=22 6=24 6b=9 7=0 7c=3 7d=4 7b=1 8=11 9=0 10=0 total=131
    KIT_NE3_VALIDATE_ITEMS_1_GATES_PASS
