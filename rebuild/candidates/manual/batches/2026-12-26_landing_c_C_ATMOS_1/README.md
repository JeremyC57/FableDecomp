# Landing c_C_ATMOS_1 (2026-12-26): LF, kit C_ATMOS_1 C_ATMOS_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_ATMOS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01211ab9: LEAFEQ PASS (--eh: leaf 248 bytes, 2 tied and 0 named sections, 187 bytes, 37 relocations, 14 map lines used)
    leaf equality 01214762: LEAFEQ PASS (--eh: leaf 100 bytes, 2 tied and 0 named sections, 73 bytes, 14 relocations, 7 map lines used)
    leaf equality 0121476a: LEAFEQ PASS (--eh: leaf 100 bytes, 2 tied and 0 named sections, 73 bytes, 14 relocations, 7 map lines used)
    leaf equality 0121477f: LEAFEQ PASS (--eh: leaf 137 bytes, 2 tied and 0 named sections, 73 bytes, 14 relocations, 3 map lines used)
    leaf equality 01214787: LEAFEQ PASS (--eh: leaf 137 bytes, 2 tied and 0 named sections, 73 bytes, 14 relocations, 3 map lines used)
    leaf equality 01215000: LEAFEQ PASS (--eh: leaf 335 bytes, 2 tied and 0 named sections, 57 bytes, 25 relocations, 2 map lines used)
    LEAFEQ_SITE.tsv: 18 of 18 lines used
    [step 7b] 20:44:47 +463s
    owner link: 123 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=61; LNK2005 symbols or definers gained 0
    [step 8] 20:44:49 +465s
    moves 94 expected 94
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:45:02 +478s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:45:02 +478s
    [step end] 20:45:02 +478s
    steps (s): 0=21 0b=20 0e=2 1=30 1e=1 1b=0 2=7 2b=2 3=2 3d=18 3b=22 4=61 4c=1 4d=0 4b=5 4w=0 4p=0 5=118 6=85 6b=24 7=0 7c=22 7d=21 7b=2 8=13 9=0 10=0 total=478
    KIT_C_ATMOS_1_GATES_PASS
