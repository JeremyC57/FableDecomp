# Landing ne_E1_CALLS_2 (2026-12-24): LF, kit E1_CALLS_2 E1_CALLS_2

Prepared and gated by the agent (`pending/2026-12-22_ne/E1_CALLS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account C) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 007f6150: LEAFEQ PASS (15 bytes, 0 relocations, map 1 lines)
    leaf equality 007f7850: LEAFEQ PASS (20 bytes, 1 relocations, map 2 lines)
    leaf equality 0081c700: LEAFEQ PASS (201 bytes, 1 relocations, map 2 lines)
    leaf equality 00826180: LEAFEQ PASS (103 bytes, 2 relocations, map 2 lines)
    leaf equality 00828f60: LEAFEQ PASS (103 bytes, 2 relocations, map 2 lines)
    leaf equality 0086feb0: LEAFEQ PASS (160 bytes, 3 relocations, map 2 lines)
    leaf equality 00911a00: LEAFEQ PASS (137 bytes, 4 relocations, map 4 lines)
    [step 7b] 04:48:53 +3398s
    owner link: 79 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:48:55 +3400s
    moves 44 expected 44
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:49:24 +3429s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:49:25 +3430s
    [step end] 04:49:25 +3430s
    steps (s): 0=87 0b=158 0e=4 1=95 1e=3 1b=1 2=11 2b=10 3=4 3d=440 3b=172 4=178 4c=2 4d=1 4b=1086 4w=1 4p=0 5=866 6=49 6b=129 7=0 7c=82 7d=16 7b=2 8=29 9=1 10=0 total=3430
    KIT_E1_CALLS_2_GATES_PASS
