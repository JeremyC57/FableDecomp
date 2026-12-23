# Landing b_B_DSHOW_2 (2026-12-23): LF, kit B_DSHOW_2 B_DSHOW_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_DSHOW_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01216fa0: LEAFEQ PASS (--eh: leaf 241 bytes, 2 tied and 0 named sections, 76 bytes, 19 relocations, 3 map lines used)
    leaf equality 01216fa8: LEAFEQ PASS (--eh: leaf 241 bytes, 2 tied and 0 named sections, 76 bytes, 19 relocations, 3 map lines used)
    leaf equality 01217020: LEAFEQ PASS (--eh: leaf 198 bytes, 2 tied and 0 named sections, 57 bytes, 13 relocations, 3 map lines used)
    leaf equality 012170c0: LEAFEQ PASS (--eh: leaf 241 bytes, 2 tied and 0 named sections, 76 bytes, 19 relocations, 3 map lines used)
    leaf equality 012170c8: LEAFEQ PASS (--eh: leaf 241 bytes, 2 tied and 0 named sections, 76 bytes, 19 relocations, 3 map lines used)
    leaf equality 012172c0: LEAFEQ PASS (--eh: leaf 104 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 3 map lines used)
    LEAFEQ_SITE.tsv: 1 of 1 lines used
    [step 7b] 05:00:59 +306s
    owner link: 67 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=38; LNK2005 symbols or definers gained 0
    [step 8] 05:01:00 +307s
    moves 59 expected 59
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:01:12 +319s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:01:13 +320s
    [step end] 05:01:13 +320s
    steps (s): 0=10 0b=13 0e=0 1=4 1e=1 1b=1 2=3 3=1 3d=22 3b=13 4=49 4c=0 4b=3 4w=0 4p=0 5=54 6=69 6b=38 7=0 7c=4 7d=21 7b=1 8=12 9=1 10=0 total=320
    KIT_B_DSHOW_2_GATES_PASS
