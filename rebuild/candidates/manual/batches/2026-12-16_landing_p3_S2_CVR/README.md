# Landing p3_S2_CVR (2026-12-16): PLAN3, kit S2_CVR

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_CVR/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 2 candidate objects read (1 landed compiled, 0 not compilable), 1 define the self: 1 identical pick-any copies, 0 T3 pick-any debt
    [step 7] 03:59:51 +162s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:59:51 +162s
    rename equality 00a2e860: OBJEQ_RENAME PASS (1 map lines, 2 sections, 7 symbols)
    [step 7d] 03:59:51 +162s
    leaf equality 00a31640: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    [step 7b] 03:59:52 +163s
    owner link: 2 new owner objects + 1 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:59:53 +164s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:00:01 +172s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:00:01 +172s
    [step end] 04:00:01 +172s
    steps (s): 0=6 0b=1 0e=1 1=0 1e=0 1b=0 2=2 3=0 3d=111 3b=2 4=6 4b=0 5=4 6=0 6b=29 7=0 7c=0 7d=1 7b=1 8=8 9=0 10=0 total=172
    KIT_S2_CVR_GATES_PASS
