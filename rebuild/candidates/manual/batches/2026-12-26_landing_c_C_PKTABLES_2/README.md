# Landing c_C_PKTABLES_2 (2026-12-26): LF, kit C_PKTABLES_2 C_PKTABLES_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_PKTABLES_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 012141a2: LEAFEQ PASS (--eh: leaf 183 bytes, 2 tied and 0 named sections, 54 bytes, 13 relocations, 2 map lines used)
    leaf equality 01214dc0: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 5 map lines used)
    leaf equality 01214de0: LEAFEQ PASS (--eh: leaf 73 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    leaf equality 01214e00: LEAFEQ PASS (--eh: leaf 74 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 5 map lines used)
    leaf equality 01214e12: LEAFEQ PASS (--eh: leaf 124 bytes, 2 tied and 0 named sections, 70 bytes, 15 relocations, 6 map lines used)
    leaf equality 01214e1a: LEAFEQ PASS (--eh: leaf 124 bytes, 2 tied and 0 named sections, 70 bytes, 15 relocations, 6 map lines used)
    LEAFEQ_SITE.tsv: 481 of 481 lines used
    [step 7b] 04:07:00 +1558s
    owner link: 239 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=1002; LNK2005 symbols or definers gained 0
    [step 8] 04:07:02 +1560s
    moves 152 expected 152
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:07:14 +1572s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:07:14 +1572s
    [step end] 04:07:14 +1572s
    steps (s): 0=11 0b=20 0e=1 1=21 1e=1 1b=1 2=11 2b=2 3=1 3d=8 3b=38 4=132 4c=0 4d=1 4b=0 4w=0 4p=0 5=226 6=829 6b=82 7=0 7c=5 7d=167 7b=2 8=12 9=0 10=0 total=1572
    KIT_C_PKTABLES_2_GATES_PASS
