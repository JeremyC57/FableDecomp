# Landing p3_S1_SIG4 (2026-12-16): PLAN3, kit S1_SIG4 S1_SIG4

Prepared and gated by the agent (`pending/2026-12-15_plan3/S1_SIG4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 006db0f0: OBJEQ_RENAME PASS (1 map lines, 10 sections, 12 symbols)
    rename equality 0074a260: OBJEQ_RENAME PASS (1 map lines, 16 sections, 27 symbols)
    rename equality 007e5ff0: OBJEQ_RENAME PASS (4 map lines, 21 sections, 35 symbols)
    rename equality 008110a0: OBJEQ_RENAME PASS (1 map lines, 6 sections, 9 symbols)
    [step 7d] 09:25:52 +531s
    leaf equality 004eb1a8: LEAFEQ PASS (49 bytes, 2 relocations, map 2 lines)
    [step 7b] 09:25:52 +531s
    owner link: 23 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:25:53 +532s
    moves 21 expected 21
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    [step 9] 09:26:00 +539s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:26:00 +539s
    [step end] 09:26:00 +539s
    steps (s): 0=7 0b=4 0e=0 1=3 1e=0 1b=1 2=1 3=1 3d=289 3b=13 4=15 4b=0 5=41 6=8 6b=142 7=0 7c=5 7d=0 7b=1 8=7 9=0 10=0 total=539
    KIT_S1_SIG4_GATES_PASS
