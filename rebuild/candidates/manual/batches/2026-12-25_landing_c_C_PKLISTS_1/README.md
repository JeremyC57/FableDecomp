# Landing c_C_PKLISTS_1 (2026-12-25): LF, kit C_PKLISTS_1 C_PKLISTS_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PKLISTS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c3b4d0: LEAFEQ PASS (34 bytes, 2 relocations, map 1 lines)
    leaf equality 00c3b500: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    leaf equality 00c3b520: LEAFEQ PASS (27 bytes, 1 relocations, map 1 lines)
    leaf equality 00c3b540: LEAFEQ PASS (24 bytes, 1 relocations, map 1 lines)
    leaf equality 01212ea0: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 3 map lines used)
    leaf equality 01212ec0: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 24 relocations, 3 map lines used)
    leaf equality 01213050: LEAFEQ PASS (--eh: leaf 76 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    [step 7b] 22:12:26 +354s
    owner link: 135 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=25; LNK2005 symbols or definers gained 0
    [step 8] 22:12:28 +356s
    moves 96 expected 96
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:12:40 +368s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:12:40 +368s
    [step end] 22:12:40 +368s
    steps (s): 0=13 0b=15 0e=2 1=12 1e=1 1b=2 2=13 2b=2 3=1 3d=11 3b=48 4=39 4c=1 4d=0 4b=9 4w=0 4p=0 5=130 6=7 6b=19 7=0 7c=15 7d=13 7b=2 8=12 9=0 10=0 total=368
    KIT_C_PKLISTS_1_GATES_PASS
