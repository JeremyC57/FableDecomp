# Landing gen_GEN_TICK_1 (2026-12-23): LF, kit GEN_TICK_1 GEN_TICK_1

Prepared and gated by the agent (`pending/2026-12-21_gen/GEN_TICK_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 06:08:23 +99s
    leaf equality 00c1c110: LEAFEQ PASS (129 bytes, 13 relocations, map 5 lines)
    leaf equality 01212460: LEAFEQ PASS (--eh: leaf 129 bytes, 2 tied and 0 named sections, 54 bytes, 18 relocations, 4 map lines used)
    leaf equality 00c092d0: LEAFEQ PASS (175 bytes, 14 relocations, map 5 lines)
    leaf equality 01210b6c: LEAFEQ PASS (--eh: leaf 175 bytes, 2 tied and 0 named sections, 54 bytes, 19 relocations, 4 map lines used)
    leaf equality 00c15c70: LEAFEQ PASS (90 bytes, 8 relocations, map 3 lines)
    leaf equality 01211c18: LEAFEQ PASS (--eh: leaf 90 bytes, 2 tied and 0 named sections, 54 bytes, 13 relocations, 2 map lines used)
    [step 7b] 06:08:26 +102s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 06:08:27 +103s
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:08:44 +120s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:08:45 +121s
    [step end] 06:08:45 +121s
    steps (s): 0=18 0b=6 0e=1 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=7 3b=7 4=13 4c=1 4b=15 4w=0 4p=0 5=11 6=0 6b=9 7=0 7c=1 7d=3 7b=1 8=17 9=1 10=0 total=121
    KIT_GEN_TICK_1_GATES_PASS
