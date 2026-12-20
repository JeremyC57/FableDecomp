# Landing b_B_FRAMEDATA_1 (2026-12-20): LF, kit B_FRAMEDATA_1 B_FRAMEDATA_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_FRAMEDATA_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 3 candidate objects read (1 landed compiled, 0 not compilable), 2 define the self: 2 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 12:41:41 +61s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 12:41:41 +61s
    rename equality 009fe6c0: OBJEQ_RENAME PASS (1 map lines, 11 sections, 28 symbols)
    [step 7d] 12:41:42 +62s
    leaf equality 009fe440: LEAFEQ PASS (29 bytes, 2 relocations, map 1 lines)
    [step 7b] 12:41:43 +63s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:41:43 +63s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:41:54 +74s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:41:54 +74s
    [step end] 12:41:54 +74s
    steps (s): 0=9 0b=3 0e=0 1=2 1e=0 1b=1 2=1 3=0 3d=8 3b=0 4=6 4b=7 4w=0 4p=0 5=3 6=1 6b=19 7=0 7c=1 7d=1 7b=0 8=11 9=0 10=0 total=74
    KIT_B_FRAMEDATA_1_GATES_PASS
