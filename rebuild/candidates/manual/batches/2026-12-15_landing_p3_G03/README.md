# Landing p3_G03 (2026-12-15): PLAN3, kit G03

Prepared and gated by the agent (`pending/2026-12-15_plan3/G03/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 16:02:44 +48s
    [step 7d] 16:02:45 +49s
    leaf equality 005ed860: LEAFEQ PASS (140 bytes, 3 relocations, map 3 lines)
    leaf equality 005ebfa0: LEAFEQ PASS (329 bytes, 14 relocations, map 1 lines)
    leaf equality 008a8570: LEAFEQ PASS (325 bytes, 12 relocations, map 1 lines)
    [step 7b] 16:02:48 +52s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 16:02:49 +53s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    [step 9] 16:02:57 +61s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:02:57 +61s
    [step end] 16:02:57 +61s
    steps (s): 0=7 0b=3 0e=0 1=0 1e=1 1b=0 2=1 3=1 3b=1 4=8 4b=0 5=5 6=1 6b=19 7=0 7c=1 7d=3 7b=1 8=8 9=0 10=0 total=61
    KIT_G03_GATES_PASS
