# Landing c_C_ACTPTR_3 (2026-12-27): LF, kit C_ACTPTR_3 C_ACTPTR_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_ACTPTR_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 6 rows measured, 6 unchanged, 0 changed, 0 not measured
    leaf equality 00845350: LEAFEQ PASS (617 bytes, 33 relocations, map 2 lines)
    leaf equality 008455c0: LEAFEQ PASS (641 bytes, 36 relocations, map 2 lines)
    leaf equality 008c4cb0: LEAFEQ PASS (364 bytes, 25 relocations, map 2 lines)
    leaf equality 0094d020: LEAFEQ PASS (1035 bytes, 42 relocations, map 2 lines)
    leaf equality 00956ce0: LEAFEQ PASS (170 bytes, 9 relocations, map 1 lines)
    leaf equality 00977820: LEAFEQ PASS (374 bytes, 19 relocations, map 2 lines)
    [step 7b] 19:30:06 +75s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:30:07 +76s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:30:18 +87s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:30:18 +87s
    [step end] 19:30:18 +87s
    steps (s): 0=10 0b=6 0e=1 1=2 1e=0 1b=0 2=2 2b=1 3=1 3d=5 3b=2 4=11 4c=0 4d=1 4b=1 4w=0 4p=0 5=9 6=6 6b=11 7=0 7c=0 7d=5 7b=1 8=11 9=0 10=0 total=87
    KIT_C_ACTPTR_3_GATES_PASS
