# Landing b_B_FRAMEDATA_2 (2026-12-20): LF, kit B_FRAMEDATA_2 B_FRAMEDATA_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_FRAMEDATA_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 7 candidate objects read (5 landed compiled, 0 not compilable), 5 define the self: 5 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 12:46:00 +190s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 12:46:00 +190s
    [step 7d] 12:46:00 +190s
    leaf equality 009fdbe0: LEAFEQ PASS (51 bytes, 2 relocations, map 1 lines)
    leaf equality 009fdc20: LEAFEQ PASS (136 bytes, 6 relocations, map 1 lines)
    [step 7b] 12:46:02 +192s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 12:46:03 +193s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:46:14 +204s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:46:14 +204s
    [step end] 12:46:14 +204s
    steps (s): 0=10 0b=2 0e=1 1=2 1e=0 1b=1 2=1 3=0 3d=81 3b=2 4=6 4b=12 4w=0 4p=0 5=3 6=0 6b=69 7=0 7c=0 7d=2 7b=1 8=11 9=0 10=0 total=204
    KIT_B_FRAMEDATA_2_GATES_PASS
