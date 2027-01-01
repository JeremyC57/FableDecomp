# Landing a_C_FRONTEND_1 (2027-01-01): LF, kit C_FRONTEND_1 C_FRONTEND_1

Prepared and gated by the agent (`pending/2027-01-01_a/C_FRONTEND_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 6 rows measured, 6 unchanged, 0 changed, 0 not measured
    leaf equality 004944c0: LEAFEQ PASS (26 bytes, 0 relocations, map 1 lines)
    leaf equality 00494520: LEAFEQ PASS (53 bytes, 0 relocations, map 1 lines)
    leaf equality 00494680: LEAFEQ PASS (53 bytes, 0 relocations, map 1 lines)
    leaf equality 00494770: LEAFEQ PASS (53 bytes, 0 relocations, map 1 lines)
    leaf equality 00495fe0: LEAFEQ PASS (134 bytes, 5 relocations, map 1 lines)
    leaf equality 004963a0: LEAFEQ PASS (2384 bytes, 122 relocations, map 16 lines)
    [step 7b] 21:17:25 +53s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 21:17:26 +54s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:17:35 +63s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:17:35 +63s
    [step end] 21:17:35 +63s
    steps (s): 0=13 0b=7 0e=0 1=3 1e=1 1b=0 2=1 2b=2 3=0 3d=1 3b=0 4=7 4c=0 4d=0 4b=2 4w=0 4p=0 5=6 6=1 6b=6 7=0 7c=0 7d=2 7b=1 8=9 9=0 10=0 total=63
    KIT_C_FRONTEND_1_GATES_PASS
