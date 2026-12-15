# Landing p3_N1_IDA (2026-12-15): PLAN3, kit N1_IDA

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_IDA/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00487180: OBJEQ_RENAME PASS (1 map lines, 11 sections, 14 symbols)
    rename equality 0075e3f0: OBJEQ_RENAME PASS (1 map lines, 4 sections, 6 symbols)
    rename equality 0087ba30: OBJEQ_RENAME PASS (1 map lines, 3 sections, 4 symbols)
    rename equality 0087bbf0: OBJEQ_RENAME PASS (1 map lines, 14 sections, 17 symbols)
    rename equality 0090f290: OBJEQ_RENAME PASS (1 map lines, 7 sections, 12 symbols)
    rename equality 009357f0: OBJEQ_RENAME PASS (1 map lines, 13 sections, 28 symbols)
    [step 7d] 20:55:39 +38s
    [step 7b] 20:55:39 +38s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 20:55:40 +39s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:55:48 +47s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:55:48 +47s
    [step end] 20:55:48 +47s
    steps (s): 0=7 0b=1 0e=1 1=0 1e=0 1b=1 2=1 3=0 3b=2 4=6 4b=0 5=11 6=1 6b=4 7=0 7c=2 7d=0 7b=1 8=8 9=0 10=0 total=47
    KIT_N1_IDA_GATES_PASS
