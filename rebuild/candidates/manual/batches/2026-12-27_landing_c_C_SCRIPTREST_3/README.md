# Landing c_C_SCRIPTREST_3 (2026-12-27): LF, kit C_SCRIPTREST_3 C_SCRIPTREST_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_SCRIPTREST_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 22:34:27 +107s
    [step 7d] 22:34:27 +107s
    SELECTION_CHANGE summary: 3 rows measured, 3 unchanged, 0 changed, 0 not measured
    leaf equality 00d71b30: LEAFEQ PASS (1453 bytes, 65 relocations, map 1 lines)
    leaf equality 00da4e30: LEAFEQ PASS (1389 bytes, 69 relocations, map 1 lines)
    leaf equality 00f051d0: LEAFEQ PASS (1224 bytes, 47 relocations, map 2 lines)
    [step 7b] 22:34:29 +109s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 22:34:30 +110s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:34:42 +122s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:34:43 +123s
    [step end] 22:34:43 +123s
    steps (s): 0=12 0b=1 0e=0 1=3 1e=0 1b=1 2=1 2b=1 3=1 3d=39 3b=1 4=9 4c=1 4d=0 4b=0 4w=0 4p=0 5=27 6=3 6b=6 7=0 7c=0 7d=2 7b=1 8=12 9=1 10=0 total=123
    KIT_C_SCRIPTREST_3_GATES_PASS
