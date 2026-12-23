# Landing ne_E1_SHARED_1 (2026-12-23): LF, kit E1_SHARED_1 E1_SHARED_1

Prepared and gated by the agent (`pending/2026-12-22_ne/E1_SHARED_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0087b9f0: LEAFEQ PASS (31 bytes, 0 relocations, map 1 lines)
    leaf equality 00982db0: LEAFEQ PASS (23 bytes, 1 relocations, map 1 lines)
    leaf equality 009a9940: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00a3f730: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00a606f0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00a6e570: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00cd22a4: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    [step 7b] 16:56:54 +126s
    owner link: 23 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=13; LNK2005 symbols or definers gained 0
    [step 8] 16:56:54 +126s
    moves 17 expected 17
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 16:57:10 +142s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:57:10 +142s
    [step end] 16:57:10 +142s
    steps (s): 0=12 0b=5 0e=1 1=6 1e=1 1b=0 2=3 2b=2 3=2 3d=5 3b=5 4=14 4c=1 4d=0 4b=0 4w=0 4p=0 5=32 6=1 6b=26 7=0 7c=1 7d=9 7b=0 8=16 9=0 10=0 total=142
    KIT_E1_SHARED_1_GATES_PASS
