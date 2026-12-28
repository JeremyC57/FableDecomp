# Landing c_C_MOVIE_6 (2026-12-28): LF, kit C_MOVIE_6 C_MOVIE_6

Prepared and gated by the agent (`pending/2026-12-23_c/C_MOVIE_6/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 10:21:15 +61s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 10:21:15 +61s
    [step 7d] 10:21:16 +62s
    SELECTION_CHANGE summary: 2 rows measured, 2 unchanged, 0 changed, 0 not measured
    leaf equality 00d22880: LEAFEQ PASS (1711 bytes, 92 relocations, map 5 lines)
    leaf equality 00e96660: LEAFEQ PASS (1482 bytes, 88 relocations, map 4 lines)
    [step 7b] 10:21:17 +63s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:21:18 +64s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:21:31 +77s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:21:31 +77s
    [step end] 10:21:31 +77s
    steps (s): 0=15 0b=1 0e=1 1=2 1e=3 1b=1 2=1 2b=1 3=1 3d=7 3b=2 4=6 4c=1 4d=0 4b=0 4w=0 4p=0 5=4 6=3 6b=11 7=0 7c=1 7d=1 7b=1 8=13 9=0 10=0 total=77
    KIT_C_MOVIE_6_GATES_PASS
