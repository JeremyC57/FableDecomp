# Landing lf_LF5_SELFFIX_1 (2026-12-20): LF, kit LF5_SELFFIX_1 LF5_SELFFIX_1

Prepared and gated by the agent (`pending/2026-12-20_lf5/LF5_SELFFIX_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 9 candidate objects read (7 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 01:18:57 +162s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 01:18:57 +162s
    rename equality 00a62960: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 01:18:58 +163s
    leaf equality 00533cc0: LEAFEQ PASS (98 bytes, 1 relocations, map 2 lines)
    [step 7b] 01:18:59 +164s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:19:00 +165s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:19:12 +177s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:19:12 +177s
    [step end] 01:19:12 +177s
    steps (s): 0=10 0b=2 0e=0 1=2 1e=0 1b=1 2=1 3=0 3d=21 3b=3 4=8 4b=0 4w=0 4p=0 5=4 6=1 6b=108 7=0 7c=1 7d=1 7b=1 8=12 9=0 10=0 total=177
    KIT_LF5_SELFFIX_1_GATES_PASS
