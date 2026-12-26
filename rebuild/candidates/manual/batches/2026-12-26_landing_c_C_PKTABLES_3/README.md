# Landing c_C_PKTABLES_3 (2026-12-26): LF, kit C_PKTABLES_3 C_PKTABLES_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_PKTABLES_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01214d82: LEAFEQ PASS (--eh: leaf 124 bytes, 2 tied and 0 named sections, 70 bytes, 15 relocations, 6 map lines used)
    leaf equality 01214d8a: LEAFEQ PASS (--eh: leaf 124 bytes, 2 tied and 0 named sections, 70 bytes, 15 relocations, 6 map lines used)
    leaf equality 012154a0: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 5 map lines used)
    leaf equality 012154c0: LEAFEQ PASS (--eh: leaf 73 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    leaf equality 01215790: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 5 map lines used)
    leaf equality 012157b0: LEAFEQ PASS (--eh: leaf 73 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    LEAFEQ_SITE.tsv: 50 of 50 lines used
    [step 7b] 08:33:10 +1071s
    owner link: 185 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=108; LNK2005 symbols or definers gained 0
    [step 8] 08:33:11 +1072s
    moves 202 expected 202
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:33:24 +1085s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:33:24 +1085s
    [step end] 08:33:24 +1085s
    steps (s): 0=12 0b=21 0e=2 1=9 1e=1 1b=1 2=14 2b=2 3=1 3d=35 3b=68 4=70 4c=1 4d=0 4b=4 4w=0 4p=0 5=170 6=539 6b=31 7=0 7c=3 7d=86 7b=1 8=13 9=0 10=0 total=1085
    KIT_C_PKTABLES_3_GATES_PASS
