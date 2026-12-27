# Landing c_C_PKLISTS_2 (2026-12-25): LF, kit C_PKLISTS_2 C_PKLISTS_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_PKLISTS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c47c40: LEAFEQ PASS (175 bytes, 19 relocations, map 4 lines)
    leaf equality 01214600: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 3 map lines used)
    leaf equality 01214620: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 3 map lines used)
    leaf equality 01215420: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 3 map lines used)
    leaf equality 01215440: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 3 map lines used)
    leaf equality 01215710: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 3 map lines used)
    leaf equality 01215730: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 3 map lines used)
    [step 7b] 23:39:20 +295s
    owner link: 106 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=27; LNK2005 symbols or definers gained 0
    [step 8] 23:39:21 +296s
    moves 69 expected 69
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:39:34 +309s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:39:34 +309s
    [step end] 23:39:34 +309s
    steps (s): 0=17 0b=11 0e=1 1=8 1e=0 1b=2 2=11 2b=2 3=1 3d=12 3b=44 4=33 4c=1 4d=0 4b=4 4w=0 4p=0 5=100 6=2 6b=21 7=1 7c=8 7d=15 7b=1 8=13 9=0 10=0 total=309
    KIT_C_PKLISTS_2_GATES_PASS
