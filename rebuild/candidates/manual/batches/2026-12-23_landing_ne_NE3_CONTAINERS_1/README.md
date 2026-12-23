# Landing ne_NE3_CONTAINERS_1 (2026-12-23): LF, kit NE3_CONTAINERS_1 NE3_CONTAINERS_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_CONTAINERS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c18c00: LEAFEQ PASS (335 bytes, 6 relocations, map 3 lines)
    leaf equality 00c194f0: LEAFEQ PASS (268 bytes, 22 relocations, map 8 lines)
    leaf equality 00c32ba0: LEAFEQ PASS (80 bytes, 6 relocations, map 6 lines)
    leaf equality 00c32bf0: LEAFEQ PASS (223 bytes, 22 relocations, map 8 lines)
    leaf equality 00c32f10: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 012120d8: LEAFEQ PASS (--eh: leaf 268 bytes, 2 tied and 0 named sections, 70 bytes, 29 relocations, 6 map lines used)
    leaf equality 012120e0: LEAFEQ PASS (--eh: leaf 268 bytes, 2 tied and 0 named sections, 70 bytes, 29 relocations, 6 map lines used)
    [step 7b] 13:17:40 +228s
    owner link: 30 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 13:17:41 +229s
    moves 37 expected 37
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:17:53 +241s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:17:53 +241s
    [step end] 13:17:53 +241s
    steps (s): 0=22 0b=11 0e=0 1=14 1e=0 1b=1 2=4 2b=2 3=1 3d=10 3b=20 4=31 4c=1 4d=0 4b=19 4w=0 4p=0 5=53 6=11 6b=17 7=0 7c=6 7d=4 7b=1 8=12 9=0 10=0 total=241
    KIT_NE3_CONTAINERS_1_GATES_PASS
