# Landing ne_NE3_EVENT_UPDATE_1 (2026-12-23): LF, kit NE3_EVENT_UPDATE_1 NE3_EVENT_UPDATE_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_EVENT_UPDATE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c25e20: LEAFEQ PASS (35 bytes, 0 relocations, map 1 lines)
    leaf equality 00c25e50: LEAFEQ PASS (35 bytes, 0 relocations, map 1 lines)
    leaf equality 00c25e80: LEAFEQ PASS (10 bytes, 0 relocations, map 1 lines)
    leaf equality 01211584: LEAFEQ PASS (--eh: leaf 100 bytes, 2 tied and 0 named sections, 54 bytes, 13 relocations, 3 map lines used)
    leaf equality 01211596: LEAFEQ PASS (--eh: leaf 100 bytes, 2 tied and 0 named sections, 54 bytes, 13 relocations, 3 map lines used)
    leaf equality 012115a8: LEAFEQ PASS (--eh: leaf 100 bytes, 2 tied and 0 named sections, 54 bytes, 13 relocations, 3 map lines used)
    NUMBER_SYMBOL.tsv: 1 of 1 lines used
    [step 7b] 05:25:44 +307s
    owner link: 106 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=36; LNK2005 symbols or definers gained 0
    [step 8] 05:25:45 +308s
    moves 15 expected 15
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:25:56 +319s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:25:56 +319s
    [step end] 05:25:56 +319s
    steps (s): 0=14 0b=24 0e=1 1=8 1e=1 1b=0 2=3 3=1 3d=7 3b=8 4=50 4c=1 4b=8 4w=0 4p=0 5=93 6=44 6b=10 7=0 7c=29 7d=4 7b=1 8=11 9=0 10=0 total=319
    KIT_NE3_EVENT_UPDATE_1_GATES_PASS
