# Landing gen_GEN_LIST_1 (2026-12-22): LF, kit GEN_LIST_1 GEN_LIST_1

Prepared and gated by the agent (`pending/2026-12-21_gen/GEN_LIST_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01213b80: LEAFEQ PASS (73 bytes, 7 relocations, map 3 lines)
    leaf equality 01213ba0: LEAFEQ PASS (448 bytes, 24 relocations, map 6 lines)
    leaf equality 01213ba8: LEAFEQ PASS (448 bytes, 24 relocations, map 7 lines)
    leaf equality 01213bb0: LEAFEQ PASS (448 bytes, 24 relocations, map 6 lines)
    leaf equality 01213bc8: LEAFEQ PASS (168 bytes, 10 relocations, map 5 lines)
    leaf equality 01213bd0: LEAFEQ PASS (168 bytes, 10 relocations, map 5 lines)
    leaf equality 01213bde: LEAFEQ PASS (168 bytes, 10 relocations, map 6 lines)
    [step 7b] 16:45:45 +584s
    owner link: 196 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=9; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=100; LNK2005 symbols or definers gained 0
    [step 8] 16:45:47 +586s
    moves 79 expected 79
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 16:45:58 +597s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 1
    [step 10] 16:45:59 +598s
    [step end] 16:45:59 +598s
    steps (s): 0=12 0b=48 0e=1 1=16 1e=0 1b=1 2=5 3=1 3d=6 3b=33 4=80 4c=1 4b=11 4w=0 4p=0 5=214 6=73 6b=23 7=0 7c=47 7d=11 7b=2 8=11 9=1 10=0 total=598
    KIT_GEN_LIST_1_GATES_PASS
