# Landing p3_N1_E1P0 (2026-12-16): PLAN3, kit N1_E1P0 N1_E1P0

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_E1P0/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 10:00:06 +47s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 10:00:06 +47s
    [step 7d] 10:00:06 +47s
    leaf equality 00bc6b50: LEAFEQ PASS (597 bytes, 33 relocations, map 1 lines)
    leaf equality 00be1e20: LEAFEQ PASS (77 bytes, 2 relocations, map 1 lines)
    [step 7b] 10:00:08 +49s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:00:08 +49s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 10:00:17 +58s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:00:17 +58s
    [step end] 10:00:17 +58s
    steps (s): 0=8 0b=3 0e=1 1=2 1e=0 1b=1 2=1 3=0 3d=1 3b=0 4=9 4b=6 5=5 6=3 6b=7 7=0 7c=0 7d=2 7b=0 8=9 9=0 10=0 total=58
    KIT_N1_E1P0_GATES_PASS
