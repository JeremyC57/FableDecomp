# Landing ap_P2_PG_1 (2026-12-18): PLAN5, kit P2_PG_1 P2_PG_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/P2_PG_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 07:06:02 +98s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:06:02 +98s
    rename equality 00438ff0: OBJEQ_RENAME PASS (1 map lines, 5 sections, 6 symbols)
    rename equality 0048f230: OBJEQ_RENAME PASS (1 map lines, 12 sections, 23 symbols)
    [step 7d] 07:06:03 +99s
    leaf equality 00438000: LEAFEQ PASS (11 bytes, 1 relocations, map 2 lines)
    [step 7b] 07:06:04 +100s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 07:06:04 +100s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:06:14 +110s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:06:14 +110s
    [step end] 07:06:14 +110s
    steps (s): 0=9 0b=2 0e=1 1=3 1e=0 1b=1 2=0 3=1 3d=18 3b=3 4=9 4b=8 4w=0 4p=0 5=5 6=0 6b=37 7=0 7c=1 7d=1 7b=0 8=10 9=0 10=0 total=110
    KIT_P2_PG_1_GATES_PASS
