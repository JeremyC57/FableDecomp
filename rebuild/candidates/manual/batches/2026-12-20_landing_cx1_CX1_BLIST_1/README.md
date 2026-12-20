# Landing cx1_CX1_BLIST_1 (2026-12-20): LF, kit CX1_BLIST_1 CX1_BLIST_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_BLIST_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 05:53:00 +47s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 05:53:00 +47s
    rename equality 00cb13f0: OBJEQ_RENAME PASS (1 map lines, 8 sections, 8 symbols)
    rename equality 00cb1900: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    [step 7d] 05:53:01 +48s
    leaf equality 00cb1030: LEAFEQ PASS (197 bytes, 12 relocations, map 3 lines)
    [step 7b] 05:53:02 +49s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:53:03 +50s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:53:12 +59s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:53:13 +60s
    [step end] 05:53:13 +60s
    steps (s): 0=9 0b=2 0e=1 1=4 1e=0 1b=1 2=1 3=0 3d=5 3b=3 4=7 4b=0 4w=0 4p=0 5=5 6=0 6b=9 7=0 7c=1 7d=1 7b=1 8=9 9=1 10=0 total=60
    KIT_CX1_BLIST_1_GATES_PASS
