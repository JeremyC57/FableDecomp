# Landing b_B_MOVIE_1 (2026-12-23): LF, kit B_MOVIE_1 B_MOVIE_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_MOVIE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:13:34 +91s
    rename equality 00548520: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 07:13:35 +92s
    leaf equality 005482d0: LEAFEQ PASS (120 bytes, 10 relocations, map 4 lines)
    leaf equality 00548530: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 00548540: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    [step 7b] 07:13:38 +95s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 07:13:39 +96s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:13:55 +112s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:13:55 +112s
    [step end] 07:13:55 +112s
    steps (s): 0=18 0b=4 0e=1 1=3 1e=1 1b=0 2=2 2b=2 3=2 3d=9 3b=1 4=14 4c=1 4b=2 4w=0 4p=0 5=7 6=10 6b=13 7=0 7c=1 7d=3 7b=1 8=16 9=0 10=0 total=112
    KIT_B_MOVIE_1_GATES_PASS
