# Landing gen_GEN_VIS_1 (2026-12-22): LF, kit GEN_VIS_1 GEN_VIS_1

Prepared and gated by the agent (`pending/2026-12-21_gen/GEN_VIS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c2ac70: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c2ac80: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 01213575: LEAFEQ PASS (65 bytes, 5 relocations, map 4 lines)
    leaf equality 01213587: LEAFEQ PASS (65 bytes, 5 relocations, map 4 lines)
    leaf equality 01213599: LEAFEQ PASS (77 bytes, 5 relocations, map 3 lines)
    leaf equality 012135ab: LEAFEQ PASS (80 bytes, 5 relocations, map 4 lines)
    leaf equality 012135bd: LEAFEQ PASS (80 bytes, 5 relocations, map 4 lines)
    [step 7b] 16:50:06 +177s
    owner link: 30 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=20; LNK2005 symbols or definers gained 0
    [step 8] 16:50:07 +178s
    moves 31 expected 31
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 16:50:20 +191s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:50:20 +191s
    [step end] 16:50:20 +191s
    steps (s): 0=11 0b=7 0e=1 1=5 1e=1 1b=0 2=2 3=1 3d=5 3b=11 4=17 4c=1 4b=0 4w=0 4p=0 5=38 6=44 6b=22 7=0 7c=2 7d=9 7b=1 8=13 9=0 10=0 total=191
    KIT_GEN_VIS_1_GATES_PASS
