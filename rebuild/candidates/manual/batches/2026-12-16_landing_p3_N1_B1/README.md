# Landing p3_N1_B1 (2026-12-16): PLAN3, kit N1_B1 N1_B1

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_B1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 10:49:43 +69s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 10:49:43 +69s
    [step 7d] 10:49:43 +69s
    leaf equality 00446be0: LEAFEQ PASS (296 bytes, 15 relocations, map 2 lines)
    leaf equality 00449420: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 10:49:45 +71s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:49:45 +71s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 10:49:53 +79s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:49:53 +79s
    [step end] 10:49:53 +79s
    steps (s): 0=7 0b=2 0e=0 1=2 1e=1 1b=0 2=2 3=0 3d=29 3b=2 4=9 4b=0 5=5 6=3 6b=7 7=0 7c=0 7d=2 7b=0 8=8 9=0 10=0 total=79
    KIT_N1_B1_GATES_PASS
