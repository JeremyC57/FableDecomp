# Landing a_A_PUSH_1 (2026-12-31): LF, kit A_PUSH_1 A_PUSH_1

Prepared and gated by the agent (`pending/2026-12-31_a/A_PUSH_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00726160: OBJEQ_RENAME PASS (2 map lines, 32 sections, 43 symbols)
    rename equality 00726610: OBJEQ_RENAME PASS (1 map lines, 4 sections, 5 symbols)
    rename equality 00726660: OBJEQ_RENAME PASS (0 map lines, 2 sections, 2 symbols)
    [step 7d] 05:05:23 +138s
    SELECTION_CHANGE summary: 5 rows measured, 5 unchanged, 0 changed, 0 not measured
    leaf equality 00725b70: LEAFEQ PASS (201 bytes, 7 relocations, map 2 lines)
    leaf equality 00726340: LEAFEQ PASS (713 bytes, 24 relocations, map 1 lines)
    [step 7b] 05:05:25 +140s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:05:26 +141s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:05:38 +153s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:05:38 +153s
    [step end] 05:05:38 +153s
    steps (s): 0=10 0b=9 0e=1 1=3 1e=1 1b=1 2=3 2b=1 3=1 3d=47 3b=3 4=9 4c=0 4d=0 4b=29 4w=0 4p=0 5=8 6=0 6b=9 7=0 7c=2 7d=2 7b=1 8=12 9=0 10=0 total=153
    KIT_A_PUSH_1_GATES_PASS
