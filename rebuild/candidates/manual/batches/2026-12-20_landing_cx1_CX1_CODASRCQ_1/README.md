# Landing cx1_CX1_CODASRCQ_1 (2026-12-20): LF, kit CX1_CODASRCQ_1 CX1_CODASRCQ_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_CODASRCQ_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c43810: OBJEQ_RENAME PASS (1 map lines, 2 sections, 5 symbols)
    rename equality 00c43a10: OBJEQ_RENAME PASS (1 map lines, 5 sections, 8 symbols)
    rename equality 00c43e20: OBJEQ_RENAME PASS (1 map lines, 2 sections, 11 symbols)
    rename equality 00c43ec0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 10 symbols)
    rename equality 00c43f80: OBJEQ_RENAME PASS (1 map lines, 2 sections, 6 symbols)
    rename equality 00c44170: OBJEQ_RENAME PASS (1 map lines, 2 sections, 9 symbols)
    [step 7d] 09:46:28 +97s
    [step 7b] 09:46:29 +98s
    owner link: 10 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:46:30 +99s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:46:39 +108s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:46:39 +108s
    [step end] 09:46:39 +108s
    steps (s): 0=9 0b=5 0e=0 1=2 1e=0 1b=1 2=1 3=0 3d=13 3b=8 4=9 4b=3 4w=0 4p=0 5=16 6=0 6b=26 7=0 7c=4 7d=1 7b=1 8=9 9=0 10=0 total=108
    KIT_CX1_CODASRCQ_1_GATES_PASS
