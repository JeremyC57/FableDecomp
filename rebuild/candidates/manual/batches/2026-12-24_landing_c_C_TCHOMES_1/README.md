# Landing c_C_TCHOMES_1 (2026-12-24): LF, kit C_TCHOMES_1 C_TCHOMES_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_TCHOMES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0073b120: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 007710f0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 01:39:29 +135s
    SELECTION_CHANGE summary: 8 rows measured, 8 unchanged, 0 changed, 0 not measured
    leaf equality 004d959d: LEAFEQ PASS (50 bytes, 2 relocations, map 2 lines)
    leaf equality 007b7a70: LEAFEQ PASS (226 bytes, 6 relocations, map 1 lines)
    leaf equality 008b8900: LEAFEQ PASS (59 bytes, 3 relocations, map 2 lines)
    [step 7b] 01:39:31 +137s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:39:32 +138s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:39:46 +152s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:39:46 +152s
    [step end] 01:39:46 +152s
    steps (s): 0=15 0b=6 0e=1 1=4 1e=0 1b=1 2=1 2b=2 3=2 3d=6 3b=7 4=14 4c=0 4d=0 4b=26 4w=0 4p=0 5=15 6=1 6b=30 7=0 7c=3 7d=2 7b=1 8=14 9=0 10=0 total=152
    KIT_C_TCHOMES_1_GATES_PASS
