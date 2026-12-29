# Landing c_C_NHEAD_5 (2026-12-29): LF, kit C_NHEAD_5 C_NHEAD_5

Prepared and gated by the agent (`pending/2026-12-23_c/C_NHEAD_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009f1040: LEAFEQ PASS (180 bytes, 3 relocations, map 3 lines)
    leaf equality 00a75460: LEAFEQ PASS (49 bytes, 1 relocations, map 2 lines)
    leaf equality 00a754a0: LEAFEQ PASS (49 bytes, 1 relocations, map 2 lines)
    leaf equality 00a75790: LEAFEQ PASS (88 bytes, 0 relocations, map 1 lines)
    leaf equality 00a757f0: LEAFEQ PASS (84 bytes, 0 relocations, map 1 lines)
    leaf equality 00b619b0: LEAFEQ PASS (64 bytes, 5 relocations, map 3 lines)
    leaf equality 00d0c410: LEAFEQ PASS (5373 bytes, 268 relocations, map 1 lines)
    [step 7b] 19:20:08 +481s
    owner link: 73 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:20:09 +482s
    moves 46 expected 46
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:20:21 +494s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:20:21 +494s
    [step end] 19:20:21 +494s
    steps (s): 0=15 0b=20 0e=2 1=11 1e=1 1b=1 2=3 2b=3 3=1 3d=69 3b=31 4=64 4c=1 4d=0 4b=70 4w=0 4p=0 5=88 6=14 6b=57 7=0 7c=7 7d=22 7b=1 8=12 9=0 10=0 total=494
    KIT_C_NHEAD_5_GATES_PASS
