# Landing c_C_DISKFILE_2 (2026-12-25): LF, kit C_DISKFILE_2 C_DISKFILE_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_DISKFILE_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a382e0: LEAFEQ PASS (198 bytes, 13 relocations, map 1 lines)
    leaf equality 00a39010: LEAFEQ PASS (378 bytes, 30 relocations, map 1 lines)
    leaf equality 00a5b260: LEAFEQ PASS (265 bytes, 22 relocations, map 2 lines)
    leaf equality 00a60aa0: LEAFEQ PASS (388 bytes, 25 relocations, map 1 lines)
    leaf equality 00ae8680: LEAFEQ PASS (386 bytes, 34 relocations, map 1 lines)
    leaf equality 00aeac90: LEAFEQ PASS (546 bytes, 41 relocations, map 1 lines)
    leaf equality 00b2c8e0: LEAFEQ PASS (599 bytes, 25 relocations, map 2 lines)
    [step 7b] 17:04:22 +168s
    owner link: 25 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 17:04:24 +170s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:04:39 +185s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:04:39 +185s
    [step end] 17:04:39 +185s
    steps (s): 0=14 0b=3 0e=0 1=3 1e=1 1b=0 2=2 2b=1 3=1 3d=23 3b=1 4=17 4c=1 4d=0 4b=0 4w=0 4p=0 5=37 6=32 6b=21 7=0 7c=1 7d=9 7b=2 8=15 9=0 10=0 total=185
    KIT_C_DISKFILE_2_GATES_PASS
