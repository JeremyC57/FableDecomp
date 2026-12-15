# Landing p3_S2_SPLIT26H (2026-12-15): PLAN3, kit S2_SPLIT26H

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_SPLIT26H/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 21:23:29 +40s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:23:29 +40s
    [step 7d] 21:23:29 +40s
    leaf equality 007bb800: LEAFEQ PASS (147 bytes, 8 relocations, map 2 lines)
    leaf equality 007f1930: LEAFEQ PASS (391 bytes, 16 relocations, map 2 lines)
    [step 7b] 21:23:31 +42s
    owner link: 2 new owner objects + 2 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:23:32 +43s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 21:23:40 +51s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:23:40 +51s
    [step end] 21:23:40 +51s
    steps (s): 0=7 0b=0 0e=1 1=0 1e=1 1b=0 2=1 3=0 3b=2 4=6 4b=0 5=3 6=2 6b=17 7=0 7c=0 7d=2 7b=1 8=8 9=0 10=0 total=51
    KIT_S2_SPLIT26H_GATES_PASS
