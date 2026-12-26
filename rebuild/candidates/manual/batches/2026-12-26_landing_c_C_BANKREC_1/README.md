# Landing c_C_BANKREC_1 (2026-12-26): LF, kit C_BANKREC_1 C_BANKREC_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_BANKREC_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01213d80: LEAFEQ PASS (--eh: leaf 410 bytes, 2 tied and 0 named sections, 89 bytes, 28 relocations, 9 map lines used)
    leaf equality 01213d8b: LEAFEQ PASS (--eh: leaf 410 bytes, 2 tied and 0 named sections, 89 bytes, 28 relocations, 9 map lines used)
    leaf equality 01213d93: LEAFEQ PASS (--eh: leaf 410 bytes, 2 tied and 0 named sections, 89 bytes, 28 relocations, 9 map lines used)
    leaf equality 01214110: LEAFEQ PASS (--eh: leaf 325 bytes, 2 tied and 0 named sections, 54 bytes, 28 relocations, 3 map lines used)
    leaf equality 01214e30: LEAFEQ PASS (--eh: leaf 91 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 2 map lines used)
    leaf equality 01214e42: LEAFEQ PASS (--eh: leaf 140 bytes, 2 tied and 0 named sections, 73 bytes, 15 relocations, 7 map lines used)
    leaf equality 01214e4a: LEAFEQ PASS (--eh: leaf 140 bytes, 2 tied and 0 named sections, 73 bytes, 15 relocations, 7 map lines used)
    [step 7b] 12:11:27 +224s
    owner link: 61 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=27; LNK2005 symbols or definers gained 0
    [step 8] 12:11:28 +225s
    moves 66 expected 66
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:11:40 +237s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:11:40 +237s
    [step end] 12:11:40 +237s
    steps (s): 0=11 0b=7 0e=2 1=18 1e=1 1b=1 2=5 2b=1 3=1 3d=10 3b=24 4=28 4c=1 4d=0 4b=2 4w=0 4p=0 5=51 6=25 6b=16 7=0 7c=2 7d=17 7b=1 8=12 9=0 10=0 total=237
    KIT_C_BANKREC_1_GATES_PASS
