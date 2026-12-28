# Landing c_C_MISSROWS_1 (2026-12-28): LF, kit C_MISSROWS_1 C_MISSROWS_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_MISSROWS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00a5c910: OBJEQ_RENAME PASS (0 map lines, 28 sections, 40 symbols)
    rename equality 00a5c9b0: OBJEQ_RENAME PASS (0 map lines, 28 sections, 40 symbols)
    rename equality 00a26290: OBJEQ_RENAME PASS (0 map lines, 2 sections, 3 symbols)
    rename equality 00a265b0: OBJEQ_RENAME PASS (0 map lines, 7 sections, 7 symbols)
    [step 7d] 01:56:43 +176s
    SELECTION_CHANGE summary: 18 rows measured, 18 unchanged, 0 changed, 0 not measured
    leaf equality 00a4c1c0: LEAFEQ PASS (12 bytes, 1 relocations, map 1 lines)
    [step 7b] 01:56:45 +178s
    owner link: 18 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=169; LNK2005 symbols or definers gained 0
    [step 8] 01:56:46 +179s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:57:00 +193s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:57:00 +193s
    [step end] 01:57:00 +193s
    steps (s): 0=19 0b=7 0e=1 1=6 1e=1 1b=0 2=5 2b=2 3=1 3d=0 3b=1 4=17 4c=0 4d=1 4b=3 4w=0 4p=0 5=28 6=23 6b=54 7=1 7c=5 7d=2 7b=1 8=14 9=0 10=0 total=193
    KIT_C_MISSROWS_1_GATES_PASS
