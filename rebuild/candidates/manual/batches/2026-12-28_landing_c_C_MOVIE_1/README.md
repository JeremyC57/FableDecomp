# Landing c_C_MOVIE_1 (2026-12-28): LF, kit C_MOVIE_1 C_MOVIE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_MOVIE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 09:43:24 +58s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 09:43:24 +58s
    [step 7d] 09:43:24 +58s
    SELECTION_CHANGE summary: 2 rows measured, 2 unchanged, 0 changed, 0 not measured
    leaf equality 00ce15e0: LEAFEQ PASS (954 bytes, 58 relocations, map 5 lines)
    leaf equality 00df4be0: LEAFEQ PASS (531 bytes, 35 relocations, map 4 lines)
    [step 7b] 09:43:26 +60s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:43:27 +61s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:43:39 +73s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:43:39 +73s
    [step end] 09:43:39 +73s
    steps (s): 0=12 0b=5 0e=0 1=2 1e=1 1b=0 2=1 2b=1 3=1 3d=1 3b=1 4=6 4c=1 4d=0 4b=9 4w=0 4p=1 5=3 6=2 6b=10 7=0 7c=0 7d=2 7b=1 8=12 9=0 10=0 total=73
    KIT_C_MOVIE_1_GATES_PASS
