# Landing p3_K03 (2026-12-15): PLAN3, kit K03

Prepared and gated by the agent (`pending/2026-12-15_plan3/K03/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    strong-definition pre-check: 1 row objects, 0 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link) (STRONGDEF.txt)
    [step 7] 14:10:53 +28s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 14:10:53 +28s
    rename equality 00580371: OBJEQ_RENAME PASS (5 map lines, 6 sections, 12 symbols)
    [step 7d] 14:10:54 +29s
    [step 7b] 14:10:54 +29s
    owner link: 1 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 14:10:55 +30s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 4
    [step 9] 14:11:06 +41s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:11:06 +41s
    [step end] 14:11:06 +41s
    steps (s): 0=10 0b=1 0e=1 1=0 1e=0 1b=0 2=2 3=0 3b=3 4=6 4b=0 5=2 6=2 6b=1 7=0 7c=1 7d=0 7b=1 8=11 9=0 10=0 total=41
    KIT_K03_GATES_PASS
