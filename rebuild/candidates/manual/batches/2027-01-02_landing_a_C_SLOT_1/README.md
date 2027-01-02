# Landing a_C_SLOT_1 (2027-01-02): LF, kit C_SLOT_1 C_SLOT_1

Prepared and gated by the agent (`pending/2027-01-02_a/C_SLOT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 11:01:29 +1369s
    SELECTION_CHANGE summary: 219 rows measured, 219 unchanged, 0 changed, 0 not measured
    leaf equality 006faa90: LEAFEQ PASS (346 bytes, 22 relocations, map 1 lines)
    leaf equality 0089a510: LEAFEQ PASS (460 bytes, 11 relocations, map 1 lines)
    leaf equality 0089a880: LEAFEQ PASS (481 bytes, 10 relocations, map 1 lines)
    leaf equality 009fd910: LEAFEQ PASS (92 bytes, 0 relocations, map 1 lines)
    leaf equality 00a243b0: LEAFEQ PASS (91 bytes, 0 relocations, map 1 lines)
    [step 7b] 11:01:34 +1374s
    owner link: 219 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=288; LNK2005 symbols or definers gained 0
    [step 8] 11:01:36 +1376s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:01:47 +1387s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 11:01:47 +1387s
    [step end] 11:01:47 +1387s
    steps (s): 0=15 0b=115 0e=1 1=10 1e=1 1b=0 2=6 2b=2 3=1 3d=1 3b=2 4=358 4c=1 4d=0 4b=20 4w=0 4p=0 5=549 6=111 6b=47 7=0 7c=128 7d=5 7b=2 8=11 9=0 10=0 total=1387
    KIT_C_SLOT_1_GATES_PASS
