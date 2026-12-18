# Landing ap_P2_VIL_2 (2026-12-18): PLAN5, kit P2_VIL_2 P2_VIL_2

Prepared and gated by the agent (`pending/2026-12-18_autoport/P2_VIL_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 06:22:23 +69s
    rename equality 0065b6dd: OBJEQ_RENAME PASS (1 map lines, 38 sections, 45 symbols)
    rename equality 0065ce88: OBJEQ_RENAME PASS (0 map lines, 2 sections, 2 symbols)
    rename equality 0066122a: OBJEQ_RENAME PASS (0 map lines, 3 sections, 2 symbols)
    rename equality 007ee4d0: OBJEQ_RENAME PASS (1 map lines, 16 sections, 22 symbols)
    [step 7d] 06:22:25 +71s
    [step 7b] 06:22:25 +71s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 06:22:26 +72s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:22:36 +82s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:22:36 +82s
    [step end] 06:22:36 +82s
    steps (s): 0=8 0b=2 0e=1 1=1 1e=0 1b=1 2=1 3=0 3d=12 3b=2 4=8 4b=5 4w=0 4p=0 5=7 6=0 6b=20 7=0 7c=2 7d=0 7b=1 8=10 9=0 10=0 total=82
    KIT_P2_VIL_2_GATES_PASS
