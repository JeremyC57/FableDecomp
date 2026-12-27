# Landing c_C_PKTABLES_5 (2026-12-26): LF, kit C_PKTABLES_5 C_PKTABLES_5

Prepared and gated by the agent (`pending/2026-12-23_c/C_PKTABLES_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 012129d8: LEAFEQ PASS (--eh: leaf 105 bytes, 2 tied and 0 named sections, 70 bytes, 15 relocations, 5 map lines used)
    leaf equality 012137ed: LEAFEQ PASS (--eh: leaf 65 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    leaf equality 01214449: LEAFEQ PASS (--eh: leaf 65 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    leaf equality 01214522: LEAFEQ PASS (--eh: leaf 65 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    leaf equality 01214534: LEAFEQ PASS (--eh: leaf 77 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    leaf equality 01214546: LEAFEQ PASS (--eh: leaf 65 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    LEAFEQ_SITE.tsv: 5 of 5 lines used
    [step 7b] 13:27:27 +333s
    owner link: 92 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=46; LNK2005 symbols or definers gained 0
    [step 8] 13:27:28 +334s
    moves 90 expected 90
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:27:40 +346s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:27:40 +346s
    [step end] 13:27:40 +346s
    steps (s): 0=12 0b=11 0e=1 1=5 1e=0 1b=1 2=6 2b=2 3=0 3d=8 3b=29 4=33 4c=0 4d=0 4b=5 4w=0 4p=0 5=73 6=101 6b=13 7=0 7c=3 7d=30 7b=1 8=12 9=0 10=0 total=346
    KIT_C_PKTABLES_5_GATES_PASS
