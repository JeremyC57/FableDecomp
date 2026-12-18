# Landing ap_P2_BF_3 (2026-12-18): PLAN5, kit P2_BF_3 P2_BF_3

Prepared and gated by the agent (`pending/2026-12-18_autoport/P2_BF_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 10:48:48 +42s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 10:48:48 +42s
    rename equality 00a5f420: OBJEQ_RENAME PASS (2 map lines, 2 sections, 3 symbols)
    rename equality 00a62110: OBJEQ_RENAME PASS (3 map lines, 2 sections, 3 symbols)
    rename equality 00a635c0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 3 symbols)
    [step 7d] 10:48:49 +43s
    [step 7b] 10:48:50 +44s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:48:50 +44s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:49:00 +54s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:49:00 +54s
    [step end] 10:49:00 +54s
    steps (s): 0=9 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=0 3d=4 3b=4 4=5 4b=0 4w=0 4p=0 5=5 6=0 6b=10 7=0 7c=1 7d=1 7b=0 8=10 9=0 10=0 total=54
    KIT_P2_BF_3_GATES_PASS
