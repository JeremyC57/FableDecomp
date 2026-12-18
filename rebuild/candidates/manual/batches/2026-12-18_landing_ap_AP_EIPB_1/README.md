# Landing ap_AP_EIPB_1 (2026-12-18): PLAN5, kit AP_EIPB_1 AP_EIPB_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/AP_EIPB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 02:33:29 +51s
    rename equality 00b3aa60: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b3aa70: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b3aa90: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b8fda0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b8fdb0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 02:33:31 +53s
    [step 7b] 02:33:31 +53s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 02:33:32 +54s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:33:41 +63s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:33:41 +63s
    [step end] 02:33:41 +63s
    steps (s): 0=8 0b=2 0e=1 1=2 1e=0 1b=0 2=1 3=1 3d=4 3b=3 4=4 4b=0 4w=1 4p=0 5=7 6=0 6b=16 7=0 7c=2 7d=0 7b=1 8=9 9=0 10=0 total=63
    KIT_AP_EIPB_1_GATES_PASS
