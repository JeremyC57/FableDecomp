# Landing ne_NE3_ITEM_TABLE_1 (2026-12-23): LF, kit NE3_ITEM_TABLE_1 NE3_ITEM_TABLE_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_ITEM_TABLE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c1fef0: LEAFEQ_NUMBER_SYMBOL 00c1fef0 +0x3: 0x012b3444 -> ??_7CItemTable@@6B@, a class table of the object: 12 slots, vtgate2 OK, deleting destructor 0x00c1fed0 LEAFEQ_NUMBER_SYMBOL 00c1fef0 +0x9: 0x012b3420 -> ??_7CItem@@6B@, a class table of the object: 9 slots, vtgate2 OK, deleting destructor 0x00c1fed0 ; step-4 grade RELOCATION_MATCH, HEAD MATCH
    leaf equality 00c1fef0: LEAFEQ PASS (14 bytes, 2 relocations, map 1 lines)
    leaf equality 00c202f0: LEAFEQ PASS (74 bytes, 7 relocations, map 5 lines)
    leaf equality 00c35170: LEAFEQ PASS (16 bytes, 1 relocations, map 2 lines)
    leaf equality 00c35190: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 012129f0: LEAFEQ PASS (--eh: leaf 74 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    NUMBER_SYMBOL.tsv: 4 of 4 lines used
    [step 7b] 06:28:38 +182s
    owner link: 31 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 06:28:40 +184s
    moves 29 expected 29
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:28:54 +198s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:28:55 +199s
    [step end] 06:28:55 +199s
    steps (s): 0=15 0b=12 0e=1 1=8 1e=1 1b=0 2=2 2b=3 3=1 3d=9 3b=14 4=19 4c=1 4b=3 4w=0 4p=0 5=32 6=19 6b=30 7=0 7c=5 7d=6 7b=2 8=14 9=1 10=0 total=199
    KIT_NE3_ITEM_TABLE_1_GATES_PASS
