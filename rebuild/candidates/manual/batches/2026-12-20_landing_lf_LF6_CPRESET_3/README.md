# Landing lf_LF6_CPRESET_3 (2026-12-20): LF, kit LF6_CPRESET_3 LF6_CPRESET_3

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_CPRESET_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 02:55:13 +314s
    rename equality 00a7c0a0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00a8cb70: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 02:55:14 +315s
    leaf equality 00a9a420: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 00a9ced0: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    [step 7b] 02:55:15 +316s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 02:55:16 +317s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:55:28 +329s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:55:28 +329s
    [step end] 02:55:28 +329s
    steps (s): 0=11 0b=2 0e=0 1=3 1e=0 1b=1 2=1 3=0 3d=5 3b=3 4=6 4b=0 4w=0 4p=0 5=8 6=0 6b=273 7=0 7c=1 7d=1 7b=1 8=12 9=0 10=0 total=329
    KIT_LF6_CPRESET_3_GATES_PASS
