# Landing ap_P3_TCGA_1 (2026-12-18): PLAN5, kit P3_TCGA_1 P3_TCGA_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/P3_TCGA_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 4 candidate objects read (2 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 18:17:19 +62s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 18:17:19 +62s
    rename equality 004bbfc0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 004bbfd0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    [step 7d] 18:17:20 +63s
    [step 7b] 18:17:20 +63s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 18:17:21 +64s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:17:32 +75s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:17:32 +75s
    [step end] 18:17:32 +75s
    steps (s): 0=10 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=0 3d=4 3b=4 4=3 4b=6 4w=0 4p=0 5=3 6=0 6b=26 7=0 7c=1 7d=0 7b=1 8=11 9=0 10=0 total=75
    KIT_P3_TCGA_1_GATES_PASS
