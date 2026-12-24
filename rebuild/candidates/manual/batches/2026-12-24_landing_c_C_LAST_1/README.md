# Landing c_C_LAST_1 (2026-12-24): LF, kit C_LAST_1 C_LAST_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_LAST_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bd91c0: LEAFEQ PASS (54 bytes, 1 relocations, map 1 lines)
    leaf equality 00bd9200: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00c46c40: LEAFEQ PASS (25 bytes, 1 relocations, map 2 lines)
    leaf equality 00c46c60: LEAFEQ PASS (25 bytes, 1 relocations, map 2 lines)
    leaf equality 00c46c80: LEAFEQ PASS (22 bytes, 1 relocations, map 2 lines)
    leaf equality 00c46ca0: LEAFEQ PASS (22 bytes, 1 relocations, map 2 lines)
    leaf equality 00c5c130: LEAFEQ PASS (109 bytes, 2 relocations, map 1 lines)
    [step 7b] 12:18:27 +192s
    owner link: 17 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 12:18:28 +193s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:18:40 +205s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:18:40 +205s
    [step end] 12:18:40 +205s
    steps (s): 0=19 0b=7 0e=1 1=8 1e=0 1b=1 2=2 2b=2 3=2 3d=46 3b=5 4=15 4c=0 4d=0 4b=3 4w=0 4p=0 5=20 6=5 6b=48 7=0 7c=2 7d=5 7b=1 8=12 9=0 10=0 total=205
    KIT_C_LAST_1_GATES_PASS
