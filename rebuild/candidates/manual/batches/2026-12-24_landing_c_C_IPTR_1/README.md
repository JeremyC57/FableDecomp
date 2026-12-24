# Landing c_C_IPTR_1 (2026-12-24): LF, kit C_IPTR_1 C_IPTR_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_IPTR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00926660: LEAFEQ PASS (37 bytes, 4 relocations, map 1 lines)
    leaf equality 0092fab0: LEAFEQ PASS (2508 bytes, 135 relocations, map 18 lines)
    leaf equality 00930d20: LEAFEQ PASS (37 bytes, 4 relocations, map 1 lines)
    leaf equality 00935500: LEAFEQ PASS (37 bytes, 4 relocations, map 1 lines)
    leaf equality 00935a40: LEAFEQ PASS (37 bytes, 4 relocations, map 1 lines)
    leaf equality 00936860: LEAFEQ PASS (37 bytes, 4 relocations, map 1 lines)
    leaf equality 0093a080: LEAFEQ PASS (825 bytes, 54 relocations, map 3 lines)
    [step 7b] 10:22:59 +263s
    owner link: 26 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 10:23:00 +264s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:23:14 +278s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:23:15 +279s
    [step end] 10:23:15 +279s
    steps (s): 0=18 0b=8 0e=1 1=5 1e=0 1b=1 2=1 2b=2 3=1 3d=29 3b=7 4=20 4c=0 4d=0 4b=42 4w=0 4p=0 5=33 6=16 6b=66 7=0 7c=1 7d=11 7b=1 8=14 9=1 10=0 total=279
    KIT_C_IPTR_1_GATES_PASS
