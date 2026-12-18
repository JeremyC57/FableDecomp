# Landing ap_PL_R1_1 (2026-12-18): PLAN5, kit PL_R1_1 PL_R1_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/PL_R1_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 04:29:13 +235s
    rename equality 004de0bd: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00799120: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00a755c0: OBJEQ_RENAME PASS (1 map lines, 5 sections, 9 symbols)
    rename equality 00bdc060: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 04:29:14 +236s
    [step 7b] 04:29:15 +237s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:29:15 +237s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:29:24 +246s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:29:24 +246s
    [step end] 04:29:24 +246s
    steps (s): 0=7 0b=1 0e=0 1=3 1e=0 1b=1 2=1 3=0 3d=27 3b=4 4=5 4b=4 4w=0 4p=0 5=6 6=0 6b=176 7=0 7c=1 7d=1 7b=0 8=9 9=0 10=0 total=246
    KIT_PL_R1_1_GATES_PASS
