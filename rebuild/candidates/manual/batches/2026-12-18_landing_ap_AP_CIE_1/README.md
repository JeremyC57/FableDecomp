# Landing ap_AP_CIE_1 (2026-12-18): PLAN5, kit AP_CIE_1 AP_CIE_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/AP_CIE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00b233d0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b233e0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b23430: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b23440: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b23480: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b235e0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 02:00:11 +113s
    [step 7b] 02:00:11 +113s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 02:00:12 +114s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:00:21 +123s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:00:21 +123s
    [step end] 02:00:21 +123s
    steps (s): 0=8 0b=1 0e=0 1=2 1e=0 1b=1 2=1 3=0 3d=4 3b=4 4=6 4b=0 4w=0 4p=0 5=9 6=0 6b=74 7=0 7c=2 7d=0 7b=1 8=9 9=0 10=0 total=123
    KIT_AP_CIE_1_GATES_PASS
