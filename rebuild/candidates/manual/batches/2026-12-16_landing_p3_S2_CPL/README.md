# Landing p3_S2_CPL (2026-12-16): PLAN3, kit S2_CPL

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_CPL/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 03:23:48 +41s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:23:48 +41s
    rename equality 00b4aaa0: OBJEQ_RENAME PASS (1 map lines, 10 sections, 16 symbols)
    rename equality 00b8fee0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b93660: OBJEQ_RENAME PASS (1 map lines, 11 sections, 15 symbols)
    [step 7d] 03:23:49 +42s
    [step 7b] 03:23:50 +43s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:23:51 +44s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:23:59 +52s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:23:59 +52s
    [step end] 03:23:59 +52s
    steps (s): 0=8 0b=2 0e=1 1=0 1e=0 1b=1 2=1 3=0 3d=2 3b=1 4=6 4b=4 5=6 6=3 6b=6 7=0 7c=1 7d=1 7b=1 8=8 9=0 10=0 total=52
    KIT_S2_CPL_GATES_PASS
