# Landing p3_N1_DIS (2026-12-16): PLAN3, kit N1_DIS

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_DIS/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00993b10: LEAFEQ PASS (11 bytes, 2 relocations, map 1 lines)
    leaf equality 00996ea0: LEAFEQ PASS (36 bytes, 3 relocations, map 1 lines)
    leaf equality 00996ed0: LEAFEQ PASS (36 bytes, 3 relocations, map 1 lines)
    leaf equality 00995dc0: LEAFEQ PASS (44 bytes, 2 relocations, map 2 lines)
    leaf equality 00995df0: LEAFEQ PASS (52 bytes, 4 relocations, map 3 lines)
    leaf equality 00997240: LEAFEQ PASS (73 bytes, 5 relocations, map 2 lines)
    [step 7b] 04:07:06 +155s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=8; LNK2005 symbols or definers gained 0
    [step 8] 04:07:07 +156s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 4
    [step 9] 04:07:14 +163s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:07:14 +163s
    [step end] 04:07:14 +163s
    steps (s): 0=7 0b=2 0e=1 1=0 1e=1 1b=0 2=1 3=1 3d=41 3b=3 4=9 4b=31 5=15 6=13 6b=27 7=0 7c=0 7d=3 7b=1 8=7 9=0 10=0 total=163
    KIT_N1_DIS_GATES_PASS
