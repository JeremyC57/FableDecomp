# Landing p3_N1_E1FIX (2026-12-16): PLAN3, kit N1_E1FIX N1_E1FIX

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_E1FIX/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 08:29:38 +33s
    [step 7d] 08:29:38 +33s
    leaf equality 009000f2: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 009004e0: LEAFEQ PASS (51 bytes, 5 relocations, map 1 lines)
    leaf equality 00900517: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    [step 7b] 08:29:40 +35s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 08:29:40 +35s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 08:29:48 +43s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:29:48 +43s
    [step end] 08:29:48 +43s
    steps (s): 0=7 0b=1 0e=1 1=0 1e=0 1b=1 2=1 3=0 3d=1 3b=0 4=5 4b=0 5=8 6=3 6b=5 7=0 7c=0 7d=2 7b=0 8=8 9=0 10=0 total=43
    KIT_N1_E1FIX_GATES_PASS
