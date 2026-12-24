# Landing c_C_DISKFILE_1 (2026-12-24): LF, kit C_DISKFILE_1 C_DISKFILE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_DISKFILE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009ce8d0: LEAFEQ PASS (407 bytes, 25 relocations, map 1 lines)
    leaf equality 009d1090: LEAFEQ PASS (204 bytes, 9 relocations, map 1 lines)
    leaf equality 009d1160: LEAFEQ PASS (252 bytes, 8 relocations, map 1 lines)
    leaf equality 009e97b0: LEAFEQ PASS (61 bytes, 4 relocations, map 1 lines)
    leaf equality 009f5bd0: LEAFEQ PASS (161 bytes, 7 relocations, map 1 lines)
    leaf equality 01224100: LEAFEQ PASS (49 bytes, 9 relocations, map 1 lines)
    leaf equality 0122a790: LEAFEQ PASS (40 bytes, 8 relocations, map 1 lines)
    [step 7b] 14:21:51 +213s
    owner link: 18 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols or definers gained 0
    [step 8] 14:21:52 +214s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 14:22:03 +225s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:22:03 +225s
    [step end] 14:22:03 +225s
    steps (s): 0=10 0b=5 0e=1 1=5 1e=1 1b=1 2=1 2b=2 3=1 3d=5 3b=1 4=16 4c=1 4d=0 4b=39 4w=1 4p=0 5=24 6=13 6b=79 7=0 7c=1 7d=6 7b=1 8=11 9=0 10=0 total=225
    KIT_C_DISKFILE_1_GATES_PASS
