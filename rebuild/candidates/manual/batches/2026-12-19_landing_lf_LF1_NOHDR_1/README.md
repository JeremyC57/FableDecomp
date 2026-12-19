# Landing lf_LF1_NOHDR_1 (2026-12-19): LF, kit LF1_NOHDR_1 LF1_NOHDR_1

Prepared and gated by the agent (`pending/2026-12-19_lf1/LF1_NOHDR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 005bc4b6: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00661cc0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00687c70: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 00687ce0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 00746810: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 07:47:18 +314s
    leaf equality 00446110: LEAFEQ PASS (93 bytes, 0 relocations, map 1 lines)
    [step 7b] 07:47:19 +315s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 07:47:20 +316s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:47:37 +333s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:47:37 +333s
    [step end] 07:47:37 +333s
    steps (s): 0=10 0b=2 0e=0 1=3 1e=0 1b=0 2=2 3=0 3d=11 3b=7 4=11 4b=0 4w=0 4p=0 5=14 6=1 6b=249 7=0 7c=3 7d=1 7b=1 8=17 9=0 10=0 total=333
    KIT_LF1_NOHDR_1_GATES_PASS
