# Landing a_C_CLEAN_3 (2027-01-02): LF, kit C_CLEAN_3 C_CLEAN_3

Prepared and gated by the agent (`pending/2027-01-02_a/C_CLEAN_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 01212eeb: OBJEQ_RENAME PASS (0 map lines, 14 sections, 33 symbols)
    rename equality 01212ef3: OBJEQ_RENAME PASS (0 map lines, 14 sections, 33 symbols)
    rename equality 01213050: OBJEQ_RENAME PASS (0 map lines, 13 sections, 22 symbols)
    rename equality 01213690: OBJEQ_RENAME PASS (0 map lines, 13 sections, 22 symbols)
    rename equality 01216318: OBJEQ_RENAME PASS (0 map lines, 14 sections, 35 symbols)
    [step 7d] 09:39:36 +83s
    SELECTION_CHANGE summary: 7 rows measured, 7 unchanged, 0 changed, 0 not measured
    [step 7b] 09:39:37 +84s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:39:37 +84s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:39:49 +96s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:39:49 +96s
    [step end] 09:39:49 +96s
    steps (s): 0=12 0b=2 0e=1 1=4 1e=1 1b=0 2=2 2b=2 3=1 3d=1 3b=2 4=8 4c=1 4d=0 4b=0 4w=0 4p=0 5=10 6=8 6b=25 7=0 7c=2 7d=1 7b=0 8=12 9=0 10=0 total=96
    KIT_C_CLEAN_3_GATES_PASS
