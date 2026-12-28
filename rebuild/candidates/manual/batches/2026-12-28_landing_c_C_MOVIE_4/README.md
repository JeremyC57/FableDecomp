# Landing c_C_MOVIE_4 (2026-12-28): LF, kit C_MOVIE_4 C_MOVIE_4

Prepared and gated by the agent (`pending/2026-12-23_c/C_MOVIE_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 10:05:59 +48s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 10:05:59 +48s
    [step 7d] 10:05:59 +48s
    SELECTION_CHANGE summary: 2 rows measured, 2 unchanged, 0 changed, 0 not measured
    leaf equality 00d732f0: LEAFEQ PASS (789 bytes, 27 relocations, map 4 lines)
    leaf equality 00e292c0: LEAFEQ PASS (791 bytes, 44 relocations, map 7 lines)
    [step 7b] 10:06:01 +50s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:06:01 +50s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:06:13 +62s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:06:13 +62s
    [step end] 10:06:13 +62s
    steps (s): 0=12 0b=6 0e=0 1=3 1e=0 1b=1 2=1 2b=1 3=1 3d=0 3b=1 4=6 4c=1 4d=0 4b=2 4w=0 4p=0 5=4 6=2 6b=6 7=0 7c=0 7d=2 7b=0 8=12 9=0 10=0 total=62
    KIT_C_MOVIE_4_GATES_PASS
