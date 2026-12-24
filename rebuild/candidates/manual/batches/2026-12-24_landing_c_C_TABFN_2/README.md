# Landing c_C_TABFN_2 (2026-12-24): LF, kit C_TABFN_2 C_TABFN_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_TABFN_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 007feaf0: LEAFEQ PASS (192 bytes, 6 relocations, map 1 lines)
    leaf equality 00842c00: LEAFEQ PASS (20 bytes, 2 relocations, map 2 lines)
    leaf equality 00842c20: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 00842c30: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 00842c40: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 00842c50: LEAFEQ PASS (20 bytes, 2 relocations, map 2 lines)
    leaf equality 008717a0: LEAFEQ PASS (262 bytes, 9 relocations, map 1 lines)
    [step 7b] 15:57:03 +132s
    owner link: 22 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 15:57:04 +133s
    moves 24 expected 24
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 15:57:18 +147s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:57:18 +147s
    [step end] 15:57:18 +147s
    steps (s): 0=18 0b=8 0e=1 1=5 1e=0 1b=0 2=2 2b=2 3=1 3d=14 3b=10 4=16 4c=0 4d=0 4b=2 4w=1 4p=0 5=23 6=0 6b=20 7=0 7c=4 7d=5 7b=1 8=14 9=0 10=0 total=147
    KIT_C_TABFN_2_GATES_PASS
