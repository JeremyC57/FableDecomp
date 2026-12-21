# Landing lf_LF20_STLACC_1 (2026-12-21): LF, kit LF20_STLACC_1 LF20_STLACC_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF20_STLACC_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 114 candidate objects read (112 landed compiled, 0 not compilable), 112 define the self: 108 identical pick-any copies, 0 T3 pick-any debt, 4 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 02:03:56 +443s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 02:03:56 +443s
    [step 7d] 02:03:56 +443s
    leaf equality 0040f110: LEAFEQ PASS (12 bytes, 0 relocations, map 1 lines)
    leaf equality 0040f220: LEAFEQ PASS (12 bytes, 0 relocations, map 1 lines)
    [step 7b] 02:03:58 +445s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 02:03:59 +446s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:04:12 +459s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:04:12 +459s
    [step end] 02:04:12 +459s
    steps (s): 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=3 3b=2 4=4 4b=0 4w=1 4p=0 5=4 6=1 6b=407 7=0 7c=0 7d=2 7b=1 8=13 9=0 10=0 total=459
    KIT_LF20_STLACC_1_GATES_PASS
