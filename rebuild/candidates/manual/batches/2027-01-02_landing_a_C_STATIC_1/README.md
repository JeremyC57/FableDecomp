# Landing a_C_STATIC_1 (2027-01-02): LF, kit C_STATIC_1 C_STATIC_1

Prepared and gated by the agent (`pending/2027-01-02_a/C_STATIC_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 11:03:40 +41s
    [step 7d] 11:03:40 +41s
    SELECTION_CHANGE summary: 3 rows measured, 3 unchanged, 0 changed, 0 not measured
    leaf equality 009d8690: LEAFEQ PASS (23 bytes, 2 relocations, map 1 lines)
    leaf equality 009d87f0: LEAFEQ PASS (124 bytes, 10 relocations, map 1 lines)
    leaf equality 009d8890: LEAFEQ PASS (18 bytes, 1 relocations, map 1 lines)
    [step 7b] 11:03:42 +43s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 11:03:42 +43s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    [step 9] 11:03:54 +55s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:03:54 +55s
    [step end] 11:03:54 +55s
    steps (s): 0=12 0b=3 0e=1 1=2 1e=1 1b=0 2=1 2b=2 3=1 3d=1 3b=0 4=5 4c=1 4d=0 4b=0 4w=0 4p=0 5=7 6=0 6b=3 7=0 7c=0 7d=2 7b=0 8=12 9=0 10=0 total=55
    KIT_C_STATIC_1_GATES_PASS
