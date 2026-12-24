# Landing c_C_BANK_LISTS_1 (2026-12-24): LF, kit C_BANK_LISTS_1 C_BANK_LISTS_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_BANK_LISTS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01211200: LEAFEQ PASS (--eh: leaf 76 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    leaf equality 01211220: LEAFEQ PASS (--eh: leaf 73 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    leaf equality 01211260: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 4 map lines used)
    leaf equality 01211280: LEAFEQ PASS (--eh: leaf 73 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    leaf equality 012112a0: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 4 map lines used)
    leaf equality 012112c0: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 4 map lines used)
    leaf equality 012112e0: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 5 map lines used)
    [step 7b] 18:28:59 +514s
    owner link: 93 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=39; LNK2005 symbols or definers gained 0
    [step 8] 18:29:01 +516s
    moves 68 expected 68
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:29:16 +531s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:29:16 +531s
    [step end] 18:29:16 +531s
    steps (s): 0=17 0b=20 0e=2 1=12 1e=0 1b=2 2=7 2b=2 3=1 3d=13 3b=35 4=44 4c=1 4d=0 4b=8 4w=0 4p=0 5=86 6=202 6b=25 7=0 7c=6 7d=31 7b=2 8=15 9=0 10=0 total=531
    KIT_C_BANK_LISTS_1_GATES_PASS
