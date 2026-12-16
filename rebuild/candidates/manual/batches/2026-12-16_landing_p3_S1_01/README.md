# Landing p3_S1_01 (2026-12-16): PLAN3, kit S1_01

Prepared and gated by the agent (`pending/2026-12-15_plan3/S1_01/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00419270: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 0041e61b: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    [step 7d] 05:35:52 +159s
    leaf equality 00403db0: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 0040f4a0: LEAFEQ PASS (187 bytes, 2 relocations, map 1 lines)
    leaf equality 004131d0: LEAFEQ PASS (35 bytes, 4 relocations, map 1 lines)
    [step 7b] 05:35:53 +160s
    owner link: 16 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:35:54 +161s
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 16
    [step 9] 05:36:01 +168s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:36:01 +168s
    [step end] 05:36:01 +168s
    steps (s): 0=6 0b=4 0e=0 1=1 1e=0 1b=0 2=2 3=0 3d=46 3b=11 4=13 4b=1 5=28 6=1 6b=44 7=0 7c=2 7d=1 7b=1 8=7 9=0 10=0 total=168
    KIT_S1_01_GATES_PASS
