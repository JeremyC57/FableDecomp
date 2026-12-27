# Landing c_C_TESTS_2 (2026-12-27): LF, kit C_TESTS_2 C_TESTS_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_TESTS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 008c3a80: OBJEQ_RENAME PASS (0 map lines, 2 sections, 1 symbols)
    rename equality 008c3a90: OBJEQ_RENAME PASS (0 map lines, 2 sections, 1 symbols)
    rename equality 008ef390: OBJEQ_RENAME PASS (0 map lines, 18 sections, 22 symbols)
    rename equality 008f1720: OBJEQ_RENAME PASS (0 map lines, 27 sections, 34 symbols)
    [step 7d] 19:40:58 +82s
    SELECTION_CHANGE summary: 10 rows measured, 10 unchanged, 0 changed, 0 not measured
    leaf equality 00e02950: LEAFEQ PASS (820 bytes, 45 relocations, map 1 lines)
    [step 7b] 19:41:00 +84s
    owner link: 10 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:41:01 +85s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:41:13 +97s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:41:13 +97s
    [step end] 19:41:13 +97s
    steps (s): 0=11 0b=4 0e=0 1=2 1e=1 1b=0 2=1 2b=2 3=1 3d=6 3b=2 4=15 4c=1 4d=0 4b=0 4w=0 4p=0 5=15 6=3 6b=12 7=0 7c=5 7d=2 7b=1 8=12 9=0 10=0 total=97
    KIT_C_TESTS_2_GATES_PASS
