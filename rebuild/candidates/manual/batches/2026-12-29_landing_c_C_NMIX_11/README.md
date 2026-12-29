# Landing c_C_NMIX_11 (2026-12-29): LF, kit C_NMIX_11 C_NMIX_11

Prepared and gated by the agent (`pending/2026-12-23_c/C_NMIX_11/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00905550: LEAFEQ PASS (140 bytes, 4 relocations, map 3 lines)
    leaf equality 00989bf0: LEAFEQ PASS (186 bytes, 8 relocations, map 3 lines)
    leaf equality 00cd2790: LEAFEQ PASS (14 bytes, 0 relocations, map 1 lines)
    leaf equality 00cd2860: LEAFEQ PASS (22 bytes, 1 relocations, map 1 lines)
    leaf equality 00cd2d61: LEAFEQ PASS (42 bytes, 1 relocations, map 2 lines)
    leaf equality 00cd3187: LEAFEQ PASS (20 bytes, 1 relocations, map 2 lines)
    leaf equality 00cd365e: LEAFEQ PASS (25 bytes, 1 relocations, map 2 lines)
    [step 7b] 19:10:11 +419s
    owner link: 48 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 19:10:12 +420s
    moves 54 expected 54
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:10:25 +433s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:10:26 +433s
    [step end] 19:10:26 +434s
    steps (s): 0=27 0b=11 0e=2 1=12 1e=1 1b=0 2=4 2b=2 3=1 3d=80 3b=25 4=36 4c=1 4d=0 4b=5 4w=0 4p=0 5=50 6=10 6b=133 7=0 7c=2 7d=16 7b=1 8=13 9=0 10=1 total=434
    KIT_C_NMIX_11_GATES_PASS
