# Landing c_C_NTEXT_8 (2026-12-29): LF, kit C_NTEXT_8 C_NTEXT_8

Prepared and gated by the agent (`pending/2026-12-23_c/C_NTEXT_8/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00932990: LEAFEQ PASS (435 bytes, 25 relocations, map 5 lines)
    leaf equality 00933310: LEAFEQ PASS (340 bytes, 24 relocations, map 4 lines)
    leaf equality 009b58b0: LEAFEQ PASS (98 bytes, 7 relocations, map 3 lines)
    leaf equality 00a0e0a0: LEAFEQ PASS (80 bytes, 2 relocations, map 2 lines)
    leaf equality 00a0e310: LEAFEQ PASS (187 bytes, 2 relocations, map 1 lines)
    leaf equality 00b424d0: LEAFEQ PASS (85 bytes, 3 relocations, map 2 lines)
    leaf equality 00d34fd0: LEAFEQ PASS (74 bytes, 2 relocations, map 2 lines)
    [step 7b] 00:08:46 +1209s
    owner link: 119 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 00:08:48 +1211s
    moves 111 expected 111
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:09:01 +1224s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:09:01 +1224s
    [step end] 00:09:01 +1224s
    steps (s): 0=20 0b=22 0e=2 1=20 1e=1 1b=1 2=3 2b=2 3=1 3d=257 3b=40 4=56 4c=0 4d=0 4b=493 4w=0 4p=0 5=138 6=18 6b=94 7=0 7c=6 7d=34 7b=2 8=13 9=0 10=0 total=1224
    KIT_C_NTEXT_8_GATES_PASS
