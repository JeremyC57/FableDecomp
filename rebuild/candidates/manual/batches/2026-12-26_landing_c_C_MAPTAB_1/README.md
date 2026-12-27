# Landing c_C_MAPTAB_1 (2026-12-26): LF, kit C_MAPTAB_1 C_MAPTAB_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_MAPTAB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00827040: LEAFEQ PASS (123 bytes, 7 relocations, map 4 lines)
    leaf equality 008270c0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00827880: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 008278b0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 0082e600: LEAFEQ PASS (213 bytes, 7 relocations, map 1 lines)
    leaf equality 0082e6e0: LEAFEQ PASS (150 bytes, 6 relocations, map 1 lines)
    leaf equality 0082e780: LEAFEQ PASS (215 bytes, 10 relocations, map 1 lines)
    [step 7b] 20:06:31 +155s
    owner link: 13 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 20:06:32 +156s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:06:44 +168s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:06:44 +168s
    [step end] 20:06:44 +168s
    steps (s): 0=11 0b=6 0e=0 1=3 1e=0 1b=1 2=1 2b=2 3=1 3d=28 3b=5 4=15 4c=1 4d=0 4b=10 4w=0 4p=0 5=21 6=13 6b=30 7=0 7c=1 7d=5 7b=1 8=12 9=0 10=0 total=168
    KIT_C_MAPTAB_1_GATES_PASS
