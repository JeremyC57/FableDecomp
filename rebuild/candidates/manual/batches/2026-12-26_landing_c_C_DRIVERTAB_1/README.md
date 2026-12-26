# Landing c_C_DRIVERTAB_1 (2026-12-26): LF, kit C_DRIVERTAB_1 C_DRIVERTAB_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_DRIVERTAB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c31230: OBJEQ_RENAME PASS (1 map lines, 3 sections, 4 symbols)
    rename equality 01212600: OBJEQ_RENAME PASS (8 map lines, 5 sections, 13 symbols)
    rename equality 01212612: OBJEQ_RENAME PASS (8 map lines, 5 sections, 16 symbols)
    rename equality 01212624: OBJEQ_RENAME PASS (5 map lines, 5 sections, 12 symbols)
    [step 7d] 08:13:23 +105s
    SELECTION_CHANGE summary: 11 rows measured, 11 unchanged, 0 changed, 0 not measured
    leaf equality 00c2d920: LEAFEQ PASS (69 bytes, 2 relocations, map 3 lines)
    [step 7b] 08:13:24 +106s
    owner link: 11 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 08:13:25 +107s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:13:39 +121s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:13:39 +121s
    [step end] 08:13:39 +121s
    steps (s): 0=24 0b=4 0e=1 1=5 1e=0 1b=1 2=2 2b=2 3=1 3d=13 3b=5 4=9 4c=0 4d=1 4b=4 4w=0 4p=0 5=11 6=0 6b=18 7=0 7c=3 7d=1 7b=1 8=14 9=0 10=0 total=121
    KIT_C_DRIVERTAB_1_GATES_PASS
