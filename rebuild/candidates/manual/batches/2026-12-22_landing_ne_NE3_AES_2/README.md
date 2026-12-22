# Landing ne_NE3_AES_2 (2026-12-22): LF, kit NE3_AES_2 NE3_AES_2

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_AES_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00f012d0: LEAFEQ PASS (48 bytes, 4 relocations, map 1 lines)
    leaf equality 00f01d20: LEAFEQ PASS (272 bytes, 11 relocations, map 4 lines)
    leaf equality 00f01e80: LEAFEQ PASS (48 bytes, 4 relocations, map 1 lines)
    leaf equality 00f09b10: LEAFEQ PASS (272 bytes, 11 relocations, map 4 lines)
    leaf equality 00f09ca0: LEAFEQ PASS (48 bytes, 4 relocations, map 1 lines)
    leaf equality 00f1cb50: LEAFEQ PASS (272 bytes, 11 relocations, map 4 lines)
    leaf equality 00f1ccb0: LEAFEQ PASS (48 bytes, 4 relocations, map 1 lines)
    [step 7b] 17:41:40 +267s
    owner link: 34 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=17; LNK2005 symbols or definers gained 0
    [step 8] 17:41:41 +268s
    moves 53 expected 53
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:41:53 +280s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:41:53 +280s
    [step end] 17:41:53 +280s
    steps (s): 0=12 0b=9 0e=1 1=4 1e=1 1b=0 2=2 3=1 3d=30 3b=24 4=29 4c=0 4b=0 4w=0 4p=0 5=48 6=65 6b=25 7=0 7c=0 7d=15 7b=1 8=12 9=0 10=0 total=280
    KIT_NE3_AES_2_GATES_PASS
