# Landing p3_S2_SIZE1 (2026-12-15): PLAN3, kit S2_SIZE1

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_SIZE1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00965640: LEAFEQ PASS (612 bytes, 32 relocations, map 6 lines)
    leaf equality 00966030: LEAFEQ PASS (597 bytes, 32 relocations, map 6 lines)
    leaf equality 00966cf0: LEAFEQ PASS (174 bytes, 6 relocations, map 1 lines)
    leaf equality 009687b0: LEAFEQ PASS (174 bytes, 6 relocations, map 1 lines)
    leaf equality 00663990: LEAFEQ PASS (381 bytes, 14 relocations, map 1 lines)
    leaf equality 00849f70: LEAFEQ PASS (302 bytes, 13 relocations, map 3 lines)
    [step 7b] 18:13:13 +136s
    owner link: 24 new owner objects + 25 definers: rc=145 LNK2005/LNK1169 lines=26; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=26; LNK2005 symbols or definers gained 0
    [step 8] 18:13:28 +151s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 18:13:36 +159s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:13:36 +159s
    [step end] 18:13:36 +159s
    steps (s): 0=7 0b=13 0e=1 1=0 1e=1 1b=0 2=1 3=1 3b=0 4=38 4b=0 5=44 6=7 6b=7 7=0 7c=0 7d=15 7b=15 8=8 9=0 10=0 total=159
    KIT_S2_SIZE1_GATES_PASS
