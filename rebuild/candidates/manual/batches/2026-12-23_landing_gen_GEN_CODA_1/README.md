# Landing gen_GEN_CODA_1 (2026-12-23): LF, kit GEN_CODA_1 GEN_CODA_1

Prepared and gated by the agent (`pending/2026-12-21_gen/GEN_CODA_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01215020: LEAFEQ PASS (--eh: leaf 260 bytes, 2 tied and 0 named sections, 57 bytes, 22 relocations, 9 map lines used)
    leaf equality 00c3fd20: LEAFEQ PASS (581 bytes, 49 relocations, map 6 lines)
    leaf equality 00c4d340: LEAFEQ PASS (245 bytes, 12 relocations, map 8 lines)
    leaf equality 012160a0: LEAFEQ PASS (--eh: leaf 245 bytes, 2 tied and 0 named sections, 57 bytes, 17 relocations, 7 map lines used)
    leaf equality 00c271f0: LEAFEQ PASS (846 bytes, 37 relocations, map 5 lines)
    leaf equality 012133c0: LEAFEQ PASS (--eh: leaf 846 bytes, 2 tied and 0 named sections, 54 bytes, 42 relocations, 5 map lines used)
    leaf equality 00c3ce50: LEAFEQ PASS (25 bytes, 2 relocations, map 2 lines)
    [step 7b] 05:33:18 +270s
    owner link: 85 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=22; LNK2005 symbols or definers gained 0
    [step 8] 05:33:19 +271s
    moves 56 expected 56
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:33:33 +285s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 05:33:33 +285s
    [step end] 05:33:33 +285s
    steps (s): 0=10 0b=18 0e=1 1=8 1e=1 1b=0 2=3 3=1 3d=7 3b=32 4=35 4c=1 4b=8 4w=0 4p=0 5=76 6=26 6b=11 7=0 7c=13 7d=18 7b=1 8=14 9=0 10=0 total=285
    KIT_GEN_CODA_1_GATES_PASS
