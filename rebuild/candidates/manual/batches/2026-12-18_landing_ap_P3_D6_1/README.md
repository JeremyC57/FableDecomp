# Landing ap_P3_D6_1 (2026-12-18): PLAN6, kit P3_D6_1 P3_D6_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/P3_D6_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 07:35:15 +67s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:35:15 +67s
    rename equality 0056e60a: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 0056e62d: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 005c2e5e: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    [step 7d] 07:35:17 +69s
    [step 7b] 07:35:17 +69s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 07:35:18 +70s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:35:27 +79s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:35:27 +79s
    [step end] 07:35:27 +79s
    steps (s): 0=10 0b=2 0e=0 1=3 1e=0 1b=0 2=2 3=0 3d=3 3b=5 4=6 4b=4 4w=0 4p=0 5=5 6=0 6b=26 7=0 7c=2 7d=0 7b=1 8=9 9=0 10=0 total=79
    KIT_P3_D6_1_GATES_PASS
