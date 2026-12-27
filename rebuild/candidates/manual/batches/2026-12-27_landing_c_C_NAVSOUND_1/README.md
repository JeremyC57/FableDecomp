# Landing c_C_NAVSOUND_1 (2026-12-27): LF, kit C_NAVSOUND_1 C_NAVSOUND_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_NAVSOUND_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00aab810: LEAFEQ PASS (41 bytes, 2 relocations, map 1 lines)
    leaf equality 00aac5e0: LEAFEQ PASS (136 bytes, 4 relocations, map 1 lines)
    leaf equality 00aac7d0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00aacb10: LEAFEQ PASS (58 bytes, 1 relocations, map 1 lines)
    leaf equality 00aacb50: LEAFEQ PASS (54 bytes, 1 relocations, map 1 lines)
    leaf equality 00aacda0: LEAFEQ PASS (255 bytes, 6 relocations, map 1 lines)
    leaf equality 00aacef0: LEAFEQ PASS (72 bytes, 2 relocations, map 1 lines)
    [step 7b] 18:04:31 +112s
    owner link: 15 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 18:04:32 +113s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:04:46 +127s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:04:46 +127s
    [step end] 18:04:46 +127s
    steps (s): 0=11 0b=5 0e=1 1=4 1e=1 1b=0 2=2 2b=3 3=1 3d=9 3b=3 4=14 4c=0 4d=0 4b=6 4w=0 4p=0 5=20 6=15 6b=11 7=0 7c=0 7d=5 7b=1 8=14 9=0 10=0 total=127
    KIT_C_NAVSOUND_1_GATES_PASS
