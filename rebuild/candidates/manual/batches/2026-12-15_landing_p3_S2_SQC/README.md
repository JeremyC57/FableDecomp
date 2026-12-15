# Landing p3_S2_SQC (2026-12-15): PLAN3, kit S2_SQC

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_SQC/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 16:40:39 +48s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 16:40:39 +48s
    [step 7d] 16:40:40 +49s
    leaf equality 00892f80: LEAFEQ PASS (79 bytes, 6 relocations, map 4 lines)
    leaf equality 00892fd0: LEAFEQ PASS (79 bytes, 6 relocations, map 2 lines)
    [step 7b] 16:40:41 +50s
    owner link: 2 new owner objects + 1 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 16:40:43 +52s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 16:40:52 +61s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:40:52 +61s
    [step end] 16:40:52 +61s
    steps (s): 0=8 0b=1 0e=1 1=0 1e=1 1b=0 2=1 3=0 3b=3 4=6 4b=0 5=4 6=0 6b=23 7=0 7c=1 7d=1 7b=2 8=9 9=0 10=0 total=61
    KIT_S2_SQC_GATES_PASS
