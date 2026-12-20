# Landing b_B_SURFLOCK_1 (2026-12-20): LF, kit B_SURFLOCK_1 B_SURFLOCK_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_SURFLOCK_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 37 candidate objects read (35 landed compiled, 0 not compilable), 14 define the self: 14 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 13:32:47 +93s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 13:32:47 +93s
    [step 7d] 13:32:47 +93s
    leaf equality 009f2f90: LEAFEQ PASS (39 bytes, 0 relocations, map 1 lines)
    leaf equality 009f3520: LEAFEQ PASS (162 bytes, 3 relocations, map 2 lines)
    [step 7b] 13:32:49 +95s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 13:32:49 +95s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:32:59 +105s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:32:59 +105s
    [step end] 13:32:59 +105s
    steps (s): 0=9 0b=2 0e=1 1=2 1e=0 1b=1 2=2 3=1 3d=6 3b=1 4=7 4b=14 4w=0 4p=0 5=3 6=0 6b=43 7=0 7c=0 7d=2 7b=0 8=10 9=0 10=0 total=105
    KIT_B_SURFLOCK_1_GATES_PASS
