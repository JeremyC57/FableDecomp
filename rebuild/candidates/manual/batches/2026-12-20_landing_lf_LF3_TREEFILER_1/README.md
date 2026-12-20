# Landing lf_LF3_TREEFILER_1 (2026-12-20): LF, kit LF3_TREEFILER_1 LF3_TREEFILER_1

Prepared and gated by the agent (`pending/2026-12-19_lf3/LF3_TREEFILER_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 00:41:50 +63s
    rename equality 00bca0d0: OBJEQ_RENAME PASS (1 map lines, 4 sections, 8 symbols)
    rename equality 00bca4d0: OBJEQ_RENAME PASS (1 map lines, 6 sections, 11 symbols)
    rename equality 00bf2880: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 00:41:52 +65s
    leaf equality 00bca770: LEAFEQ PASS (271 bytes, 18 relocations, map 2 lines)
    leaf equality 00bcc5f0: LEAFEQ PASS (271 bytes, 18 relocations, map 2 lines)
    [step 7b] 00:41:54 +67s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:41:54 +67s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:42:05 +78s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:42:05 +78s
    [step end] 00:42:05 +78s
    steps (s): 0=11 0b=4 0e=0 1=3 1e=0 1b=1 2=1 3=1 3d=5 3b=2 4=8 4b=3 4w=0 4p=0 5=10 6=6 6b=7 7=0 7c=2 7d=2 7b=0 8=11 9=0 10=0 total=78
    KIT_LF3_TREEFILER_1_GATES_PASS
