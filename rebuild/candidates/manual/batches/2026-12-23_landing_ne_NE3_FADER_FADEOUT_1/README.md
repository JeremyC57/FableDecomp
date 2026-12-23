# Landing ne_NE3_FADER_FADEOUT_1 (2026-12-23): LF, kit NE3_FADER_FADEOUT_1 NE3_FADER_FADEOUT_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_FADER_FADEOUT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 10:59:37 +62s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 10:59:37 +62s
    rename equality 00c11860: OBJEQ_RENAME PASS (4 map lines, 5 sections, 11 symbols)
    rename equality 00c25ea0: OBJEQ_RENAME PASS (1 map lines, 6 sections, 7 symbols)
    rename equality 012115ba: OBJEQ_RENAME PASS (4 map lines, 5 sections, 11 symbols)
    [step 7d] 10:59:38 +63s
    [step 7b] 10:59:39 +64s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 10:59:40 +65s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:59:53 +78s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:59:53 +78s
    [step end] 10:59:53 +78s
    steps (s): 0=14 0b=2 0e=1 1=3 1e=1 1b=0 2=1 2b=2 3=1 3d=7 3b=1 4=4 4c=1 4d=0 4b=8 4w=0 4p=0 5=4 6=0 6b=11 7=0 7c=1 7d=1 7b=1 8=13 9=0 10=0 total=78
    KIT_NE3_FADER_FADEOUT_1_GATES_PASS
