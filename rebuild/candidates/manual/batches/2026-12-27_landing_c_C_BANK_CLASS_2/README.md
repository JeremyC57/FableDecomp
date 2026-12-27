# Landing c_C_BANK_CLASS_2 (2026-12-27): LF, kit C_BANK_CLASS_2 C_BANK_CLASS_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_BANK_CLASS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 01215369: OBJEQ_RENAME PASS (19 map lines, 42 sections, 116 symbols)
    rename equality 01215374: OBJEQ_RENAME PASS (19 map lines, 42 sections, 116 symbols)
    rename equality 0121537f: OBJEQ_RENAME PASS (19 map lines, 42 sections, 116 symbols)
    rename equality 01215387: OBJEQ_RENAME PASS (19 map lines, 42 sections, 116 symbols)
    rename equality 01215392: OBJEQ_RENAME PASS (19 map lines, 42 sections, 116 symbols)
    [step 7d] 07:33:07 +1279s
    SELECTION_CHANGE summary: 521 rows measured, 521 unchanged, 0 changed, 0 not measured
    [step 7b] 07:33:14 +1286s
    owner link: 521 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=304; LNK2005 symbols or definers gained 0
    [step 8] 07:33:18 +1290s
    moves 0 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:33:30 +1302s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:33:30 +1302s
    [step end] 07:33:30 +1302s
    steps (s): 0=19 0b=116 0e=1 1=11 1e=1 1b=0 2=11 2b=2 3=1 3d=1 3b=0 4=194 4c=1 4d=0 4b=9 4w=0 4p=0 5=440 6=363 6b=8 7=0 7c=100 7d=7 7b=4 8=12 9=0 10=0 total=1302
    KIT_C_BANK_CLASS_2_GATES_PASS
