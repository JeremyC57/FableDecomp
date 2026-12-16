# Landing p3_N1_DISF (2026-12-16): PLAN3, kit N1_DISF

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_DISF/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 04:23:31 +29s
    [step 7d] 04:23:31 +29s
    leaf equality 00996f00: LEAFEQ PASS (46 bytes, 4 relocations, map 1 lines)
    leaf equality 00996f30: LEAFEQ PASS (52 bytes, 5 relocations, map 1 lines)
    leaf equality 009971a0: LEAFEQ PASS (49 bytes, 5 relocations, map 1 lines)
    [step 7b] 04:23:32 +30s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:23:33 +31s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 04:23:40 +38s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:23:40 +38s
    [step end] 04:23:40 +38s
    steps (s): 0=7 0b=1 0e=0 1=0 1e=1 1b=0 2=1 3=1 3d=0 3b=0 4=5 4b=0 5=5 6=5 6b=3 7=0 7c=0 7d=1 7b=1 8=7 9=0 10=0 total=38
    KIT_N1_DISF_GATES_PASS
