# Landing ne_NE3_CREATE_REVERB_1 (2026-12-22): LF, kit NE3_CREATE_REVERB_1 NE3_CREATE_REVERB_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_CREATE_REVERB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 21:07:24 +43s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:07:24 +43s
    rename equality 00c40750: OBJEQ_RENAME PASS (1 map lines, 3 sections, 6 symbols)
    [step 7d] 21:07:25 +44s
    leaf equality 00c3e640: LEAFEQ PASS (229 bytes, 8 relocations, map 5 lines)
    leaf equality 01215100: LEAFEQ PASS (229 bytes, 8 relocations, map 5 lines)
    [step 7b] 21:07:26 +45s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 21:07:27 +46s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:07:39 +58s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:07:39 +58s
    [step end] 21:07:39 +58s
    steps (s): 0=10 0b=2 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=4 3b=2 4=4 4c=0 4b=4 4w=0 4p=0 5=3 6=0 6b=9 7=0 7c=1 7d=1 7b=1 8=12 9=0 10=0 total=58
    KIT_NE3_CREATE_REVERB_1_GATES_PASS
