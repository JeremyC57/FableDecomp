# Landing c_C_KRAKEN_1 (2026-12-25): LF, kit C_KRAKEN_1 C_KRAKEN_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_KRAKEN_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00925de0: LEAFEQ PASS (47 bytes, 3 relocations, map 2 lines)
    leaf equality 00925e10: LEAFEQ PASS (47 bytes, 3 relocations, map 2 lines)
    leaf equality 00925e40: LEAFEQ PASS (71 bytes, 3 relocations, map 1 lines)
    leaf equality 00925e90: LEAFEQ PASS (47 bytes, 3 relocations, map 2 lines)
    leaf equality 00925ec0: LEAFEQ PASS (47 bytes, 3 relocations, map 2 lines)
    leaf equality 00925ef0: LEAFEQ PASS (59 bytes, 3 relocations, map 3 lines)
    leaf equality 00925f30: LEAFEQ PASS (47 bytes, 3 relocations, map 2 lines)
    [step 7b] 18:25:04 +575s
    owner link: 78 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 18:25:05 +576s
    moves 65 expected 65
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:25:21 +592s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:25:21 +592s
    [step end] 18:25:21 +592s
    steps (s): 0=20 0b=15 0e=1 1=6 1e=0 1b=0 2=3 2b=2 3=1 3d=29 3b=28 4=94 4c=1 4d=0 4b=3 4w=0 4p=0 5=139 6=158 6b=20 7=0 7c=1 7d=53 7b=1 8=16 9=0 10=0 total=592
    KIT_C_KRAKEN_1_GATES_PASS
