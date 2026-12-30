# Landing c_C_NHARD_4 (2026-12-30): LF, kit C_NHARD_4 C_NHARD_4

Prepared and gated by the agent (`pending/2026-12-23_c/C_NHARD_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00aeac90: LEAFEQ PASS (546 bytes, 41 relocations, map 1 lines)
    leaf equality 00aee9f0: LEAFEQ PASS (419 bytes, 7 relocations, map 2 lines)
    leaf equality 00af0610: LEAFEQ PASS (57 bytes, 2 relocations, map 3 lines)
    leaf equality 00af59a0: LEAFEQ PASS (280 bytes, 6 relocations, map 5 lines)
    leaf equality 00b0f670: LEAFEQ PASS (64 bytes, 1 relocations, map 2 lines)
    leaf equality 00415d70: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 00415dd0: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    [step 7b] 09:14:34 +440s
    owner link: 84 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=7; LNK2005 symbols or definers gained 0
    [step 8] 09:14:35 +441s
    moves 61 expected 61
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:14:47 +453s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:14:47 +453s
    [step end] 09:14:47 +453s
    steps (s): 0=16 0b=16 0e=2 1=17 1e=1 1b=0 2=3 2b=2 3=1 3d=101 3b=2 4=45 4c=1 4d=0 4b=7 4w=0 4p=0 5=99 6=15 6b=85 7=0 7c=2 7d=24 7b=1 8=12 9=0 10=0 total=453
    KIT_C_NHARD_4_GATES_PASS
