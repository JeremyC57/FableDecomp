# Landing p3_S2_LV1 (2026-12-16): PLAN3, kit S2_LV1

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_LV1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 05:08:01 +299s
    leaf equality 008cef50: LEAFEQ PASS (153 bytes, 2 relocations, map 2 lines)
    leaf equality 00a18ea0: LEAFEQ PASS (70 bytes, 1 relocations, map 1 lines)
    leaf equality 00a1fb00: LEAFEQ PASS (72 bytes, 2 relocations, map 2 lines)
    leaf equality 00a1fb50: LEAFEQ PASS (70 bytes, 1 relocations, map 2 lines)
    leaf equality 00a1fba0: LEAFEQ PASS (70 bytes, 1 relocations, map 2 lines)
    [step 7b] 05:08:03 +301s
    owner link: 11 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:08:03 +301s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 10
    [step 9] 05:08:11 +309s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:08:11 +309s
    [step end] 05:08:11 +309s
    steps (s): 0=7 0b=4 0e=0 1=0 1e=1 1b=0 2=2 3=0 3d=182 3b=10 4=12 4b=0 5=22 6=3 6b=53 7=0 7c=2 7d=2 7b=0 8=8 9=0 10=0 total=309
    KIT_S2_LV1_GATES_PASS
