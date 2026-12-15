# Landing p3_G06 (2026-12-15): PLAN3, kit G06

Prepared and gated by the agent (`pending/2026-12-15_plan3/G06/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 16:46:58 +66s
    leaf equality 0074a100: LEAFEQ PASS (137 bytes, 5 relocations, map 1 lines)
    leaf equality 0074a190: LEAFEQ PASS (75 bytes, 2 relocations, map 2 lines)
    leaf equality 0074af50: LEAFEQ PASS (856 bytes, 39 relocations, map 2 lines)
    leaf equality 0074b2b0: LEAFEQ PASS (1208 bytes, 54 relocations, map 12 lines)
    leaf equality 0074dbb0: LEAFEQ PASS (79 bytes, 5 relocations, map 1 lines)
    [step 7b] 16:47:06 +74s
    owner link: 5 new owner objects + 17 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols gained 0
    [step 8] 16:47:17 +85s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 16:47:27 +95s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:47:27 +95s
    [step end] 16:47:27 +95s
    steps (s): 0=8 0b=7 0e=1 1=0 1e=1 1b=0 2=1 3=1 3b=2 4=21 4b=3 5=11 6=4 6b=6 7=0 7c=0 7d=8 7b=11 8=10 9=0 10=0 total=95
    KIT_G06_GATES_PASS
