# Landing c_C_TABLES_A (2026-12-24): LF, kit C_TABLES_A C_TABLES_A

Prepared and gated by the agent (`pending/2026-12-23_c/C_TABLES_A/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b49950: LEAFEQ PASS (99 bytes, 2 relocations, map 1 lines)
    leaf equality 00b499c0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00b499e0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 012243d0: LEAFEQ PASS (76 bytes, 12 relocations, map 1 lines)
    leaf equality 0122aad0: LEAFEQ PASS (20 bytes, 4 relocations, map 1 lines)
    leaf equality 0098d990: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00a7d990: LEAFEQ PASS (36 bytes, 3 relocations, map 1 lines)
    [step 7b] 18:46:26 +189s
    owner link: 42 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=10; LNK2005 symbols or definers gained 0
    [step 8] 18:46:26 +190s
    moves 22 expected 22
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:46:39 +203s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:46:39 +203s
    [step end] 18:46:39 +203s
    steps (s): 0=11 0b=12 0e=1 1=4 1e=1 1b=0 2=2 2b=2 3=1 3d=9 3b=16 4=24 4c=0 4d=1 4b=5 4w=1 4p=0 5=42 6=23 6b=20 7=0 7c=3 7d=10 7b=1 8=13 9=0 10=0 total=203
    KIT_C_TABLES_A_GATES_PASS
