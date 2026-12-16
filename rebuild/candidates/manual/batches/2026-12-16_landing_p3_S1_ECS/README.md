# Landing p3_S1_ECS (2026-12-16): PLAN3, kit S1_ECS S1_ECS

Prepared and gated by the agent (`pending/2026-12-15_plan3/S1_ECS/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00784500: OBJEQ_RENAME PASS (1 map lines, 9 sections, 15 symbols)
    rename equality 00784600: OBJEQ_RENAME PASS (3 map lines, 21 sections, 28 symbols)
    rename equality 00784920: OBJEQ_RENAME PASS (1 map lines, 5 sections, 11 symbols)
    rename equality 00784bd0: OBJEQ_RENAME PASS (3 map lines, 21 sections, 34 symbols)
    [step 7d] 08:16:00 +51s
    leaf equality 007846b0: LEAFEQ PASS (624 bytes, 42 relocations, map 6 lines)
    leaf equality 00784260: LEAFEQ PASS (660 bytes, 53 relocations, map 16 lines)
    [step 7b] 08:16:02 +53s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 08:16:02 +53s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:16:11 +62s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:16:11 +62s
    [step end] 08:16:11 +62s
    steps (s): 0=7 0b=2 0e=0 1=0 1e=1 1b=0 2=1 3=1 3d=4 3b=2 4=11 4b=0 5=14 6=2 6b=4 7=0 7c=2 7d=2 7b=0 8=9 9=0 10=0 total=62
    KIT_S1_ECS_GATES_PASS
