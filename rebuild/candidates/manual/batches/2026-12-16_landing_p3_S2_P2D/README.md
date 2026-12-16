# Landing p3_S2_P2D (2026-12-16): PLAN3, kit S2_P2D

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_P2D/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 04:18:16 +29s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 04:18:16 +29s
    rename equality 00aee240: OBJEQ_RENAME PASS (1 map lines, 6 sections, 9 symbols)
    [step 7d] 04:18:17 +30s
    leaf equality 00af0880: LEAFEQ PASS (79 bytes, 0 relocations, map 2 lines)
    [step 7b] 04:18:19 +32s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:18:20 +33s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 04:18:27 +40s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:18:27 +40s
    [step end] 04:18:27 +40s
    steps (s): 0=7 0b=1 0e=0 1=1 1e=0 1b=0 2=1 3=1 3d=2 3b=1 4=9 4b=0 5=3 6=0 6b=3 7=0 7c=1 7d=2 7b=1 8=7 9=0 10=0 total=40
    KIT_S2_P2D_GATES_PASS
