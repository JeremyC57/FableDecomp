# Landing cx1_CX1_GFSER_2 (2026-12-20): LF, kit CX1_GFSER_2 CX1_GFSER_2

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_GFSER_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 1 candidate objects read (0 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 01:25:08 +289s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 01:25:08 +289s
    [step 7d] 01:25:08 +289s
    leaf equality 0074b900: LEAFEQ PASS (411 bytes, 32 relocations, map 2 lines)
    leaf equality 0074de50: LEAFEQ PASS (180 bytes, 14 relocations, map 11 lines)
    [step 7b] 01:25:10 +291s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:25:10 +291s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:25:21 +302s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:25:21 +302s
    [step end] 01:25:22 +302s
    steps (s): 0=11 0b=1 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=246 3b=4 4=5 4b=0 4w=0 4p=0 5=4 6=2 6b=10 7=0 7c=0 7d=2 7b=0 8=11 9=0 10=0 total=303
    KIT_CX1_GFSER_2_GATES_PASS
