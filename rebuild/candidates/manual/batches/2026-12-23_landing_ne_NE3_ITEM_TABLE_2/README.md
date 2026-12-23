# Landing ne_NE3_ITEM_TABLE_2 (2026-12-23): LF, kit NE3_ITEM_TABLE_2 NE3_ITEM_TABLE_2

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_ITEM_TABLE_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c42ad0: LEAFEQ PASS (122 bytes, 1 relocations, map 1 lines)
    leaf equality 012128a0: LEAFEQ PASS (--eh: leaf 83 bytes, 2 tied and 0 named sections, 70 bytes, 14 relocations, 5 map lines used)
    leaf equality 012128a8: LEAFEQ PASS (--eh: leaf 83 bytes, 2 tied and 0 named sections, 70 bytes, 14 relocations, 5 map lines used)
    leaf equality 01214330: LEAFEQ PASS (--eh: leaf 73 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 6 map lines used)
    leaf equality 01214342: LEAFEQ PASS (--eh: leaf 69 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 5 map lines used)
    leaf equality 01214388: LEAFEQ PASS (--eh: leaf 203 bytes, 2 tied and 0 named sections, 73 bytes, 16 relocations, 4 map lines used)
    leaf equality 0121439d: LEAFEQ PASS (--eh: leaf 180 bytes, 2 tied and 0 named sections, 57 bytes, 15 relocations, 5 map lines used)
    [step 7b] 08:04:40 +299s
    owner link: 99 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=17; LNK2005 symbols or definers gained 0
    [step 8] 08:04:41 +300s
    moves 32 expected 32
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:04:52 +311s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:04:52 +311s
    [step end] 08:04:52 +311s
    steps (s): 0=13 0b=16 0e=1 1=18 1e=1 1b=0 2=3 2b=2 3=1 3d=9 3b=17 4=36 4c=0 4d=1 4b=4 4w=0 4p=0 5=84 6=61 6b=9 7=0 7c=16 7d=6 7b=1 8=11 9=0 10=0 total=311
    KIT_NE3_ITEM_TABLE_2_GATES_PASS
