# Landing lf_LF3_DEFVAL_1 (2026-12-19): LF, kit LF3_DEFVAL_1 LF3_DEFVAL_1

Prepared and gated by the agent (`pending/2026-12-19_lf3/LF3_DEFVAL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:00:00 +54s
    rename equality 00cdca40: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00cdca50: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00cdca60: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00e1df50: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 07:00:01 +55s
    [step 7b] 07:00:02 +56s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 07:00:03 +57s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:00:14 +68s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:00:14 +68s
    [step end] 07:00:14 +68s
    steps (s): 0=10 0b=1 0e=1 1=2 1e=0 1b=1 2=1 3=0 3d=1 3b=4 4=9 4b=0 4w=0 4p=0 5=7 6=0 6b=16 7=0 7c=1 7d=1 7b=1 8=11 9=0 10=0 total=68
    KIT_LF3_DEFVAL_1_GATES_PASS
