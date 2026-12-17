# Landing p3_P5C_TCB_2 (2026-12-17): PLAN5, kit P5C_TCB_2 P5C_TCB_2

Prepared and gated by the agent (`pending/2026-12-15_plan3/P5C_TCB_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 3 candidate objects read (2 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 22:09:59 +128s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 22:09:59 +128s
    [step 7d] 22:10:00 +129s
    leaf equality 00662170: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 00667c00: LEAFEQ PASS (298 bytes, 7 relocations, map 2 lines)
    [step 7b] 22:10:01 +130s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 22:10:02 +131s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:10:11 +140s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:10:11 +140s
    [step end] 22:10:11 +140s
    steps (s): 0=10 0b=0 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=52 3b=1 4=6 4b=0 4w=0 4p=0 5=4 6=0 6b=48 7=0 7c=1 7d=1 7b=1 8=9 9=0 10=0 total=140
    KIT_P5C_TCB_2_GATES_PASS
