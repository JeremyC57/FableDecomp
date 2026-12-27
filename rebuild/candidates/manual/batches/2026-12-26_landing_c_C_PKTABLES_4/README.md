# Landing c_C_PKTABLES_4 (2026-12-26): LF, kit C_PKTABLES_4 C_PKTABLES_4

Prepared and gated by the agent (`pending/2026-12-23_c/C_PKTABLES_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0121171f: LEAFEQ PASS (--eh: leaf 159 bytes, 2 tied and 0 named sections, 54 bytes, 16 relocations, 3 map lines used)
    leaf equality 0121180a: LEAFEQ PASS (--eh: leaf 268 bytes, 2 tied and 0 named sections, 95 bytes, 28 relocations, 5 map lines used)
    leaf equality 01211815: LEAFEQ PASS (--eh: leaf 268 bytes, 2 tied and 0 named sections, 95 bytes, 28 relocations, 5 map lines used)
    leaf equality 01211823: LEAFEQ PASS (--eh: leaf 268 bytes, 2 tied and 0 named sections, 95 bytes, 28 relocations, 5 map lines used)
    leaf equality 01212a58: LEAFEQ PASS (--eh: leaf 123 bytes, 2 tied and 0 named sections, 57 bytes, 14 relocations, 4 map lines used)
    leaf equality 01213300: LEAFEQ PASS (--eh: leaf 115 bytes, 2 tied and 0 named sections, 54 bytes, 13 relocations, 2 map lines used)
    leaf equality 012133a0: LEAFEQ PASS (--eh: leaf 115 bytes, 2 tied and 0 named sections, 54 bytes, 13 relocations, 2 map lines used)
    [step 7b] 12:02:38 +434s
    owner link: 157 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=99; LNK2005 symbols or definers gained 0
    [step 8] 12:02:40 +436s
    moves 90 expected 90
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:02:55 +451s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:02:55 +451s
    [step end] 12:02:55 +451s
    steps (s): 0=17 0b=20 0e=2 1=8 1e=0 1b=1 2=7 2b=2 3=1 3d=31 3b=20 4=49 4c=1 4d=0 4b=5 4w=0 4p=0 5=123 6=86 6b=15 7=0 7c=27 7d=18 7b=2 8=15 9=0 10=0 total=451
    KIT_C_PKTABLES_4_GATES_PASS
