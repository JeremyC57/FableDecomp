# Landing p3_N1_E1SP (2026-12-16): PLAN3, kit N1_E1SP N1_E1SP

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_E1SP/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 09:48:39 +30s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 09:48:39 +30s
    [step 7d] 09:48:39 +30s
    leaf equality 007acaa0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 007acac0: LEAFEQ PASS (55 bytes, 6 relocations, map 1 lines)
    [step 7b] 09:48:40 +31s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:48:40 +31s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 09:48:47 +38s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:48:48 +39s
    [step end] 09:48:48 +39s
    steps (s): 0=7 0b=1 0e=0 1=2 1e=0 1b=0 2=2 3=0 3d=2 3b=2 4=4 4b=0 5=3 6=2 6b=5 7=0 7c=0 7d=1 7b=0 8=7 9=1 10=0 total=39
    KIT_N1_E1SP_GATES_PASS
