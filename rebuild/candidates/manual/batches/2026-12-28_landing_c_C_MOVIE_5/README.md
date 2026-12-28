# Landing c_C_MOVIE_5 (2026-12-28): LF, kit C_MOVIE_5 C_MOVIE_5

Prepared and gated by the agent (`pending/2026-12-23_c/C_MOVIE_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 09:57:53 +52s
    [step 7d] 09:57:53 +52s
    SELECTION_CHANGE summary: 3 rows measured, 3 unchanged, 0 changed, 0 not measured
    leaf equality 00edf3a0: LEAFEQ PASS (1387 bytes, 59 relocations, map 2 lines)
    leaf equality 00edfa00: LEAFEQ PASS (1387 bytes, 59 relocations, map 2 lines)
    leaf equality 00efc500: LEAFEQ PASS (721 bytes, 39 relocations, map 7 lines)
    [step 7b] 09:57:55 +54s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:57:56 +55s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:58:08 +67s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:58:08 +67s
    [step end] 09:58:08 +67s
    steps (s): 0=19 0b=1 0e=0 1=5 1e=0 1b=0 2=1 2b=1 3=1 3d=1 3b=1 4=6 4c=1 4d=0 4b=0 4w=0 4p=0 5=6 6=4 6b=4 7=0 7c=0 7d=2 7b=1 8=12 9=0 10=0 total=67
    KIT_C_MOVIE_5_GATES_PASS
