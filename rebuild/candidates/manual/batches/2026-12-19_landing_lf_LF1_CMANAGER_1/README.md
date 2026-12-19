# Landing lf_LF1_CMANAGER_1 (2026-12-19): PLAN5, kit LF1_CMANAGER_1 LF1_CMANAGER_1

Prepared and gated by the agent (`pending/2026-12-19_lf1/LF1_CMANAGER_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 06:15:33 +206s
    rename equality 0041cd89: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 0041cf1f: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 0041cf40: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 06:15:35 +208s
    leaf equality 0041cf33: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    [step 7b] 06:15:36 +209s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 06:15:37 +210s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:15:54 +227s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:15:54 +227s
    [step end] 06:15:54 +227s
    steps (s): 0=12 0b=3 0e=0 1=4 1e=1 1b=0 2=2 3=0 3d=1 3b=5 4=12 4b=34 4w=1 4p=0 5=9 6=0 6b=121 7=0 7c=2 7d=1 7b=1 8=17 9=0 10=0 total=227
    KIT_LF1_CMANAGER_1_GATES_PASS
