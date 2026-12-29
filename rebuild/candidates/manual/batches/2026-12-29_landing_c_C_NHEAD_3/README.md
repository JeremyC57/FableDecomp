# Landing c_C_NHEAD_3 (2026-12-29): LF, kit C_NHEAD_3 C_NHEAD_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_NHEAD_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 012134d1: LEAFEQ PASS (--eh: leaf 522 bytes, 2 tied and 0 named sections, 54 bytes, 20 relocations, 8 map lines used)
    leaf equality 01214558: LEAFEQ PASS (--eh: leaf 77 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 2 map lines used)
    leaf equality 0121456a: LEAFEQ PASS (--eh: leaf 74 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 2 map lines used)
    leaf equality 01215910: LEAFEQ PASS (--eh: leaf 784 bytes, 2 tied and 0 named sections, 111 bytes, 56 relocations, 13 map lines used)
    leaf equality 01215918: LEAFEQ PASS (--eh: leaf 784 bytes, 2 tied and 0 named sections, 111 bytes, 56 relocations, 13 map lines used)
    leaf equality 01215920: LEAFEQ PASS (--eh: leaf 784 bytes, 2 tied and 0 named sections, 111 bytes, 56 relocations, 13 map lines used)
    leaf equality 0121592b: LEAFEQ PASS (--eh: leaf 784 bytes, 2 tied and 0 named sections, 111 bytes, 56 relocations, 13 map lines used)
    [step 7b] 17:10:56 +434s
    owner link: 88 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=9; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=34; LNK2005 symbols or definers gained 0
    [step 8] 17:10:58 +436s
    moves 41 expected 41
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:11:11 +449s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:11:11 +449s
    [step end] 17:11:11 +449s
    steps (s): 0=11 0b=14 0e=3 1=12 1e=1 1b=1 2=5 2b=3 3=1 3d=108 3b=29 4=46 4c=1 4d=0 4b=21 4w=0 4p=0 5=96 6=25 6b=31 7=0 7c=8 7d=17 7b=2 8=13 9=0 10=0 total=449
    KIT_C_NHEAD_3_GATES_PASS
