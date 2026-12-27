# Landing c_C_SCRIPTREST_2 (2026-12-27): LF, kit C_SCRIPTREST_2 C_SCRIPTREST_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_SCRIPTREST_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:16:58 +61s
    [step 7d] 21:16:59 +62s
    SELECTION_CHANGE summary: 3 rows measured, 3 unchanged, 0 changed, 0 not measured
    leaf equality 00e0f4e0: LEAFEQ PASS (723 bytes, 39 relocations, map 2 lines)
    leaf equality 00e386e0: LEAFEQ PASS (523 bytes, 27 relocations, map 1 lines)
    leaf equality 00efeb60: LEAFEQ PASS (751 bytes, 37 relocations, map 5 lines)
    [step 7b] 21:17:01 +64s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:17:02 +65s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:17:13 +76s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:17:13 +76s
    [step end] 21:17:13 +76s
    steps (s): 0=16 0b=4 0e=1 1=3 1e=1 1b=0 2=1 2b=1 3=1 3d=1 3b=1 4=6 4c=1 4d=0 4b=2 4w=0 4p=0 5=15 6=3 6b=4 7=0 7c=1 7d=2 7b=1 8=11 9=0 10=0 total=76
    KIT_C_SCRIPTREST_2_GATES_PASS
