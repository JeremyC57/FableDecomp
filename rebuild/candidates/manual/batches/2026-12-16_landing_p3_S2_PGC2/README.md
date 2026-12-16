# Landing p3_S2_PGC2 (2026-12-16): PLAN3, kit S2_PGC2

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_PGC2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 03:38:05 +29s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:38:05 +29s
    rename equality 00aee240: OBJEQ_RENAME PASS (1 map lines, 6 sections, 9 symbols)
    [step 7d] 03:38:06 +30s
    leaf equality 00af08d0: LEAFEQ PASS (101 bytes, 0 relocations, map 1 lines)
    [step 7b] 03:38:07 +31s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:38:07 +31s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 03:38:16 +40s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:38:16 +40s
    [step end] 03:38:16 +40s
    steps (s): 0=7 0b=1 0e=0 1=0 1e=1 1b=0 2=1 3=1 3d=2 3b=1 4=6 4b=0 5=4 6=0 6b=4 7=0 7c=1 7d=1 7b=0 8=9 9=0 10=0 total=40
    KIT_S2_PGC2_GATES_PASS
