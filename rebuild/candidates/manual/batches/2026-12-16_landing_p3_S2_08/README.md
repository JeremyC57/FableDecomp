# Landing p3_S2_08 (2026-12-16): PLAN3, kit S2_08

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_08/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 008d9350: OBJEQ_RENAME PASS (5 map lines, 15 sections, 23 symbols)
    [step 7d] 04:12:54 +78s
    leaf equality 008c58f0: LEAFEQ PASS (78 bytes, 2 relocations, map 2 lines)
    leaf equality 008c5980: LEAFEQ PASS (78 bytes, 2 relocations, map 2 lines)
    leaf equality 008ce040: LEAFEQ PASS (179 bytes, 7 relocations, map 1 lines)
    leaf equality 008ce100: LEAFEQ PASS (165 bytes, 7 relocations, map 1 lines)
    [step 7b] 04:12:56 +80s
    owner link: 7 new owner objects + 2 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:12:57 +81s
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 04:13:05 +89s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:13:05 +89s
    [step end] 04:13:05 +89s
    steps (s): 0=6 0b=3 0e=1 1=0 1e=0 1b=0 2=2 3=0 3d=5 3b=6 4=9 4b=2 5=12 6=6 6b=25 7=0 7c=1 7d=2 7b=1 8=8 9=0 10=0 total=89
    KIT_S2_08_GATES_PASS
