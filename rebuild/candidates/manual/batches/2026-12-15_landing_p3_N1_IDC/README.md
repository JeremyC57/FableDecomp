# Landing p3_N1_IDC (2026-12-15): PLAN3, kit N1_IDC

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_IDC/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 21:12:25 +65s
    rename equality 0088e2a0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    [step 7d] 21:12:26 +66s
    leaf equality 004fcfe0: LEAFEQ PASS (21 bytes, 0 relocations, map 1 lines)
    leaf equality 004fd000: LEAFEQ PASS (17 bytes, 0 relocations, map 1 lines)
    leaf equality 006c20b0: LEAFEQ PASS (109 bytes, 1 relocations, map 2 lines)
    [step 7b] 21:12:28 +68s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:12:28 +68s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 21:12:36 +76s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:12:37 +77s
    [step end] 21:12:37 +77s
    steps (s): 0=7 0b=2 0e=1 1=0 1e=1 1b=0 2=1 3=1 3b=3 4=8 4b=8 5=6 6=0 6b=27 7=0 7c=1 7d=2 7b=0 8=8 9=1 10=0 total=77
    KIT_N1_IDC_GATES_PASS
