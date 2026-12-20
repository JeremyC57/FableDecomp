# Landing cx1_CX1_REDEF_1 (2026-12-20): LF, kit CX1_REDEF_1 CX1_REDEF_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_REDEF_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 3 candidate objects read (1 landed compiled, 0 not compilable), 2 define the self: 2 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 03:49:22 +61s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:49:22 +61s
    [step 7d] 03:49:22 +61s
    leaf equality 00556930: LEAFEQ PASS (79 bytes, 0 relocations, map 1 lines)
    leaf equality 00556a40: LEAFEQ PASS (1457 bytes, 38 relocations, map 1 lines)
    [step 7b] 03:49:24 +63s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:49:25 +64s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:49:34 +73s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:49:34 +73s
    [step end] 03:49:35 +74s
    steps (s): 0=10 0b=2 0e=0 1=2 1e=1 1b=0 2=1 3=0 3d=4 3b=1 4=5 4b=0 4w=0 4p=0 5=5 6=0 6b=29 7=0 7c=0 7d=2 7b=1 8=9 9=0 10=1 total=74
    KIT_CX1_REDEF_1_GATES_PASS
