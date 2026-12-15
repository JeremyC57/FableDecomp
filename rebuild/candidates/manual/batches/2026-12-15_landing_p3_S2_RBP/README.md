# Landing p3_S2_RBP (2026-12-15): PLAN3, kit S2_RBP

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_RBP/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 008853a0: OBJEQ_RENAME PASS (0 map lines, 3 sections, 4 symbols)
    rename equality 00885680: OBJEQ_RENAME PASS (0 map lines, 10 sections, 10 symbols)
    rename equality 00885a80: OBJEQ_RENAME PASS (0 map lines, 3 sections, 3 symbols)
    [step 7d] 16:09:20 +52s
    leaf equality 008857e0: LEAFEQ PASS (279 bytes, 3 relocations, map 3 lines)
    leaf equality 008854a0: LEAFEQ PASS (470 bytes, 3 relocations, map 1 lines)
    [step 7b] 16:09:21 +53s
    owner link: 5 new owner objects + 1 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 16:09:22 +54s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 16:09:32 +64s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:09:32 +64s
    [step end] 16:09:32 +64s
    steps (s): 0=11 0b=3 0e=1 1=0 1e=1 1b=0 2=2 3=1 3b=1 4=9 4b=8 5=9 6=0 6b=3 7=0 7c=2 7d=1 7b=1 8=10 9=0 10=0 total=64
    KIT_S2_RBP_GATES_PASS
