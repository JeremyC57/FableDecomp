# Landing c_C_PMAN_1 (2026-12-23): LF, kit C_PMAN_1 C_PMAN_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PMAN_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bc5400: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00bc6b50: LEAFEQ PASS (597 bytes, 33 relocations, map 1 lines)
    leaf equality 00bce160: LEAFEQ PASS (115 bytes, 6 relocations, map 2 lines)
    leaf equality 00bd1ef0: LEAFEQ PASS (62 bytes, 6 relocations, map 1 lines)
    leaf equality 00bd1f30: LEAFEQ PASS (62 bytes, 6 relocations, map 1 lines)
    leaf equality 00bebc30: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 00beda90: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 21:54:16 +242s
    owner link: 31 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=10; LNK2005 symbols or definers gained 0
    [step 8] 21:54:17 +243s
    moves 13 expected 13
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:54:30 +256s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:54:30 +256s
    [step end] 21:54:30 +256s
    steps (s): 0=10 0b=13 0e=1 1=7 1e=0 1b=1 2=2 2b=2 3=1 3d=7 3b=7 4=25 4c=0 4d=0 4b=9 4w=0 4p=0 5=51 6=28 6b=59 7=0 7c=2 7d=16 7b=1 8=13 9=0 10=0 total=256
    KIT_C_PMAN_1_GATES_PASS
