# Landing c_C_PKTABLES_1 (2026-12-25): LF, kit C_PKTABLES_1 C_PKTABLES_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PKTABLES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 012142d0: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    leaf equality 012142f0: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    leaf equality 01214310: LEAFEQ PASS (--eh: leaf 177 bytes, 2 tied and 0 named sections, 54 bytes, 15 relocations, 7 map lines used)
    leaf equality 01214437: LEAFEQ PASS (--eh: leaf 65 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    leaf equality 01214675: LEAFEQ PASS (--eh: leaf 80 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 4 map lines used)
    leaf equality 01214ec0: LEAFEQ PASS (--eh: leaf 74 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 6 map lines used)
    leaf equality 01214f40: LEAFEQ PASS (--eh: leaf 222 bytes, 2 tied and 0 named sections, 57 bytes, 23 relocations, 8 map lines used)
    [step 7b] 20:24:25 +565s
    owner link: 146 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=59; LNK2005 symbols or definers gained 0
    [step 8] 20:24:27 +567s
    moves 131 expected 131
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:24:44 +584s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:24:44 +584s
    [step end] 20:24:44 +584s
    steps (s): 0=12 0b=18 0e=2 1=34 1e=0 1b=2 2=9 2b=2 3=1 3d=19 3b=53 4=52 4c=1 4d=0 4b=4 4w=0 4p=0 5=160 6=122 6b=22 7=0 7c=10 7d=41 7b=2 8=17 9=0 10=0 total=584
    KIT_C_PKTABLES_1_GATES_PASS
