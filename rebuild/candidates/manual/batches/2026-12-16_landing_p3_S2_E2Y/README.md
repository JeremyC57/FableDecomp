# Landing p3_S2_E2Y (2026-12-16): PLAN3, kit S2_E2Y

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_E2Y/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:12:41 +112s
    rename equality 00860300: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00892810: OBJEQ_RENAME PASS (1 map lines, 2 sections, 5 symbols)
    rename equality 00896120: OBJEQ_RENAME PASS (1 map lines, 11 sections, 92 symbols)
    rename equality 0094b740: OBJEQ_RENAME PASS (1 map lines, 17 sections, 30 symbols)
    [step 7d] 03:12:42 +113s
    [step 7b] 03:12:43 +114s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:12:44 +115s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:12:52 +123s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:12:52 +123s
    [step end] 03:12:52 +123s
    steps (s): 0=8 0b=1 0e=1 1=0 1e=0 1b=1 2=1 3=0 3d=34 3b=3 4=7 4b=0 5=8 6=2 6b=46 7=0 7c=1 7d=1 7b=1 8=8 9=0 10=0 total=123
    KIT_S2_E2Y_GATES_PASS
