# Landing lf_LF1_EVTMGR_1 (2026-12-19): LF, kit LF1_EVTMGR_1 LF1_EVTMGR_1

Prepared and gated by the agent (`pending/2026-12-19_lf1/LF1_EVTMGR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 23:45:58 +66s
    rename equality 006f9ee0: OBJEQ_RENAME PASS (2 map lines, 7 sections, 13 symbols)
    rename equality 006faa90: OBJEQ_RENAME PASS (2 map lines, 12 sections, 23 symbols)
    rename equality 006fabf0: OBJEQ_RENAME PASS (2 map lines, 9 sections, 19 symbols)
    [step 7d] 23:46:00 +68s
    leaf equality 006f90b0: LEAFEQ PASS (6 bytes, 1 relocations, map 2 lines)
    leaf equality 006f90c0: LEAFEQ PASS (6 bytes, 1 relocations, map 2 lines)
    [step 7b] 23:46:02 +70s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 23:46:03 +71s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:46:14 +82s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:46:14 +82s
    [step end] 23:46:14 +82s
    steps (s): 0=10 0b=4 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=6 3b=5 4=8 4b=2 4w=0 4p=0 5=10 6=1 6b=14 7=0 7c=2 7d=2 7b=1 8=11 9=0 10=0 total=82
    KIT_LF1_EVTMGR_1_GATES_PASS
