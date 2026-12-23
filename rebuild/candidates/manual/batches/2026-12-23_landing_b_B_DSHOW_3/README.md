# Landing b_B_DSHOW_3 (2026-12-23): LF, kit B_DSHOW_3 B_DSHOW_3

Prepared and gated by the agent (`pending/2026-12-20_b/B_DSHOW_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 012172e0: LEAFEQ PASS (--eh: leaf 82 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 4 map lines used)
    leaf equality 01217300: LEAFEQ PASS (--eh: leaf 276 bytes, 2 tied and 0 named sections, 54 bytes, 17 relocations, 3 map lines used)
    leaf equality 01217320: LEAFEQ PASS (--eh: leaf 395 bytes, 2 tied and 0 named sections, 54 bytes, 19 relocations, 3 map lines used)
    leaf equality 01217340: LEAFEQ PASS (--eh: leaf 216 bytes, 2 tied and 0 named sections, 54 bytes, 17 relocations, 7 map lines used)
    leaf equality 01217360: LEAFEQ PASS (--eh: leaf 194 bytes, 2 tied and 0 named sections, 54 bytes, 15 relocations, 7 map lines used)
    leaf equality 01217380: LEAFEQ PASS (--eh: leaf 140 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 4 map lines used)
    leaf equality 012173c0: LEAFEQ PASS (--eh: leaf 197 bytes, 2 tied and 0 named sections, 54 bytes, 17 relocations, 4 map lines used)
    [step 7b] 07:26:10 +215s
    owner link: 53 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=26; LNK2005 symbols or definers gained 0
    [step 8] 07:26:12 +217s
    moves 42 expected 42
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:26:28 +233s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:26:28 +233s
    [step end] 07:26:28 +233s
    steps (s): 0=13 0b=12 0e=1 1=5 1e=0 1b=1 2=3 2b=2 3=1 3d=6 3b=21 4=29 4c=0 4b=4 4w=0 4p=0 5=64 6=13 6b=16 7=0 7c=6 7d=17 7b=2 8=16 9=0 10=0 total=233
    KIT_B_DSHOW_3_GATES_PASS
