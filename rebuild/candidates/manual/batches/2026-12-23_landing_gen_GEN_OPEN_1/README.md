# Landing gen_GEN_OPEN_1 (2026-12-23): LF, kit GEN_OPEN_1 GEN_OPEN_1

Prepared and gated by the agent (`pending/2026-12-21_gen/GEN_OPEN_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c62bb0: LEAFEQ PASS (97 bytes, 7 relocations, map 5 lines)
    leaf equality 00c62c70: LEAFEQ PASS (378 bytes, 37 relocations, map 6 lines)
    leaf equality 00c62df0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 01216480: LEAFEQ PASS (--eh: leaf 97 bytes, 2 tied and 0 named sections, 54 bytes, 12 relocations, 4 map lines used)
    leaf equality 01216492: LEAFEQ PASS (--eh: leaf 378 bytes, 2 tied and 0 named sections, 86 bytes, 46 relocations, 3 map lines used)
    leaf equality 0121649a: LEAFEQ PASS (--eh: leaf 378 bytes, 2 tied and 0 named sections, 86 bytes, 46 relocations, 3 map lines used)
    leaf equality 012164a2: LEAFEQ PASS (--eh: leaf 378 bytes, 2 tied and 0 named sections, 86 bytes, 46 relocations, 3 map lines used)
    [step 7b] 06:04:40 +247s
    owner link: 21 new owner objects + 25 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=8; LNK2005 symbols or definers gained 0
    [step 8] 06:04:54 +261s
    moves 21 expected 21
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:05:18 +285s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:05:18 +285s
    [step end] 06:05:18 +285s
    steps (s): 0=19 0b=9 0e=1 1=9 1e=1 1b=1 2=2 2b=2 3=2 3d=10 3b=17 4=31 4c=0 4b=0 4w=1 4p=0 5=78 6=24 6b=19 7=0 7c=1 7d=19 7b=14 8=24 9=0 10=0 total=285
    KIT_GEN_OPEN_1_GATES_PASS
