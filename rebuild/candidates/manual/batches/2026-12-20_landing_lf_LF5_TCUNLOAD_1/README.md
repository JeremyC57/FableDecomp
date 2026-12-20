# Landing lf_LF5_TCUNLOAD_1 (2026-12-20): LF, kit LF5_TCUNLOAD_1 LF5_TCUNLOAD_1

Prepared and gated by the agent (`pending/2026-12-20_lf5/LF5_TCUNLOAD_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 151 candidate objects read (149 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 02:04:53 +498s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 02:04:53 +498s
    rename equality 00744f80: OBJEQ_RENAME PASS (2 map lines, 2 sections, 3 symbols)
    rename equality 007fb230: OBJEQ_RENAME PASS (3 map lines, 2 sections, 3 symbols)
    [step 7d] 02:04:56 +501s
    [step 7b] 02:04:56 +501s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 02:04:58 +503s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:05:16 +521s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:05:17 +521s
    [step end] 02:05:17 +522s
    steps (s): 0=17 0b=2 0e=0 1=4 1e=1 1b=0 2=2 3=1 3d=8 3b=7 4=13 4b=0 4w=0 4p=0 5=7 6=0 6b=434 7=0 7c=3 7d=0 7b=2 8=18 9=0 10=1 total=522
    KIT_LF5_TCUNLOAD_1_GATES_PASS
