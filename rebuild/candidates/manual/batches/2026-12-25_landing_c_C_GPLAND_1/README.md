# Landing c_C_GPLAND_1 (2026-12-25): LF, kit C_GPLAND_1 C_GPLAND_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_GPLAND_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00bfc510: OBJEQ_RENAME PASS (1 map lines, 6 sections, 7 symbols)
    rename equality 00bfd3b0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 3 symbols)
    rename equality 00bfdd70: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    [step 7d] 00:29:55 +110s
    SELECTION_CHANGE summary: 22 rows measured, 22 unchanged, 0 changed, 0 not measured
    leaf equality 00bddee0: LEAFEQ PASS (78 bytes, 1 relocations, map 2 lines)
    leaf equality 00bde0c0: LEAFEQ PASS (155 bytes, 3 relocations, map 3 lines)
    [step 7b] 00:29:56 +111s
    owner link: 22 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:29:57 +112s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:30:09 +124s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:30:09 +124s
    [step end] 00:30:09 +124s
    steps (s): 0=16 0b=6 0e=0 1=4 1e=1 1b=0 2=2 2b=2 3=1 3d=11 3b=6 4=13 4c=1 4d=0 4b=3 4w=1 4p=0 5=21 6=2 6b=12 7=0 7c=7 7d=1 7b=1 8=12 9=0 10=0 total=124
    KIT_C_GPLAND_1_GATES_PASS
