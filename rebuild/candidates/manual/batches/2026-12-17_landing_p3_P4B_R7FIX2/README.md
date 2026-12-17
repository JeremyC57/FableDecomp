# Landing p3_P4B_R7FIX2 (2026-12-17): PLAN4, kit P4B_R7FIX2 P4B_R7FIX2

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4B_R7FIX2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 04:59:02 +576s
    leaf equality 0059b5d7: LEAFEQ PASS (69 bytes, 2 relocations, map 3 lines)
    leaf equality 006f2760: LEAFEQ PASS (70 bytes, 1 relocations, map 2 lines)
    leaf equality 006f27b0: LEAFEQ PASS (70 bytes, 1 relocations, map 2 lines)
    leaf equality 00813530: LEAFEQ PASS (70 bytes, 1 relocations, map 2 lines)
    leaf equality 00a617e0: LEAFEQ PASS (136 bytes, 6 relocations, map 3 lines)
    [step 7b] 04:59:04 +578s
    owner link: 19 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:59:05 +579s
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 6
    [step 9] 04:59:15 +589s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:59:15 +589s
    [step end] 04:59:15 +589s
    steps (s): 0=13 0b=3 0e=1 1=5 1e=1 1b=0 2=2 3=0 3d=223 3b=17 4=16 4b=0 4w=0 4p=0 5=41 6=0 6b=249 7=0 7c=4 7d=2 7b=1 8=10 9=0 10=0 total=589
    KIT_P4B_R7FIX2_GATES_PASS
