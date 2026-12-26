# Landing c_C_PKLISTS_3 (2026-12-26): LF, kit C_PKLISTS_3 C_PKLISTS_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_PKLISTS_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 012156a0: LEAFEQ PASS (--eh: leaf 147 bytes, 2 tied and 0 named sections, 108 bytes, 23 relocations, 10 map lines used)
    leaf equality 012156ab: LEAFEQ PASS (--eh: leaf 147 bytes, 2 tied and 0 named sections, 108 bytes, 23 relocations, 10 map lines used)
    leaf equality 012156b6: LEAFEQ PASS (--eh: leaf 147 bytes, 2 tied and 0 named sections, 108 bytes, 23 relocations, 10 map lines used)
    leaf equality 012156be: LEAFEQ PASS (--eh: leaf 147 bytes, 2 tied and 0 named sections, 108 bytes, 23 relocations, 10 map lines used)
    leaf equality 01215750: LEAFEQ PASS (--eh: leaf 79 bytes, 2 tied and 0 named sections, 54 bytes, 11 relocations, 5 map lines used)
    leaf equality 01215770: LEAFEQ PASS (--eh: leaf 73 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 5 map lines used)
    LEAFEQ_SITE.tsv: 14 of 14 lines used
    [step 7b] 15:12:10 +354s
    owner link: 85 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=38; LNK2005 symbols or definers gained 0
    [step 8] 15:12:11 +355s
    moves 87 expected 87
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 15:12:23 +367s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:12:23 +367s
    [step end] 15:12:23 +367s
    steps (s): 0=14 0b=7 0e=1 1=5 1e=0 1b=1 2=5 2b=2 3=0 3d=18 3b=26 4=28 4c=0 4d=1 4b=4 4w=0 4p=0 5=61 6=134 6b=19 7=0 7c=2 7d=25 7b=1 8=12 9=0 10=0 total=367
    KIT_C_PKLISTS_3_GATES_PASS
