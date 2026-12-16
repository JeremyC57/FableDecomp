# Landing p3_S1_SIG5 (2026-12-16): PLAN3, kit S1_SIG5 S1_SIG5

Prepared and gated by the agent (`pending/2026-12-15_plan3/S1_SIG5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 09:37:39 +47s
    rename equality 0073e2f0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00783c50: OBJEQ_RENAME PASS (2 map lines, 2 sections, 3 symbols)
    rename equality 00784920: OBJEQ_RENAME PASS (1 map lines, 5 sections, 11 symbols)
    [step 7d] 09:37:40 +48s
    [step 7b] 09:37:40 +48s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:37:41 +49s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 09:37:50 +58s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:37:50 +58s
    [step end] 09:37:50 +58s
    steps (s): 0=7 0b=1 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=7 3b=3 4=8 4b=0 5=5 6=0 6b=9 7=0 7c=1 7d=0 7b=1 8=9 9=0 10=0 total=58
    KIT_S1_SIG5_GATES_PASS
