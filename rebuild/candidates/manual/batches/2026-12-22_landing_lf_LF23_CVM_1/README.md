# Landing lf_LF23_CVM_1 (2026-12-22): LF, kit LF23_CVM_1 LF23_CVM_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF23_CVM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a85340: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    leaf equality 00a857d0: LEAFEQ PASS (25 bytes, 1 relocations, map 2 lines)
    leaf equality 00a858f0: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    leaf equality 00bef9a0: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    leaf equality 00befc80: LEAFEQ PASS (25 bytes, 1 relocations, map 2 lines)
    leaf equality 00befca0: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    leaf equality 00cbded0: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    [step 7b] 06:47:38 +275s
    owner link: 31 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=24; LNK2005 symbols or definers gained 0
    [step 8] 06:47:39 +276s
    moves 36 expected 36
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:47:51 +288s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:47:52 +289s
    [step end] 06:47:52 +289s
    steps (s): 0=11 0b=14 0e=1 1=3 1e=1 1b=0 2=4 3=1 3d=7 3b=50 4=42 4b=0 4w=1 4p=0 5=70 6=0 6b=41 7=0 7c=0 7d=28 7b=1 8=12 9=1 10=0 total=289
    KIT_LF23_CVM_1_GATES_PASS
