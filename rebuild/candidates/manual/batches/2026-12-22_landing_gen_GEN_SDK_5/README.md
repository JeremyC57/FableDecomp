# Landing gen_GEN_SDK_5 (2026-12-22): LF, kit GEN_SDK_5 GEN_SDK_5

Prepared and gated by the agent (`pending/2026-12-21_gen/GEN_SDK_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c565f0: LEAFEQ PASS (535 bytes, 32 relocations, map 9 lines)
    leaf equality 00c568f0: LEAFEQ PASS (334 bytes, 13 relocations, map 2 lines)
    leaf equality 00c56a40: LEAFEQ PASS (656 bytes, 38 relocations, map 13 lines)
    leaf equality 01216210: LEAFEQ PASS (--eh: leaf 147 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 6 map lines used)
    leaf equality 01216250: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 76 bytes, 18 relocations, 4 map lines used)
    leaf equality 01216258: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 76 bytes, 18 relocations, 4 map lines used)
    leaf equality 01224bc0: LEAFEQ PASS (22 bytes, 4 relocations, map 3 lines)
    [step 7b] 23:46:21 +182s
    owner link: 44 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols or definers gained 0
    [step 8] 23:46:22 +183s
    moves 15 expected 15
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:46:34 +195s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:46:34 +195s
    [step end] 23:46:34 +195s
    steps (s): 0=13 0b=11 0e=1 1=10 1e=1 1b=1 2=4 3=1 3d=7 3b=11 4=25 4c=1 4b=5 4w=0 4p=0 5=42 6=19 6b=14 7=0 7c=4 7d=12 7b=1 8=12 9=0 10=0 total=195
    KIT_GEN_SDK_5_GATES_PASS
