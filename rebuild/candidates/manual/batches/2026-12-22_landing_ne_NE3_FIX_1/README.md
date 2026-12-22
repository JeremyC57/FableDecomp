# Landing ne_NE3_FIX_1 (2026-12-22): LF, kit NE3_FIX_1 NE3_FIX_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_FIX_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00419d90: LEAFEQ PASS (218 bytes, 19 relocations, map 1 lines)
    leaf equality 0046329e: LEAFEQ PASS (150 bytes, 12 relocations, map 2 lines)
    leaf equality 006bbc30: LEAFEQ PASS (504 bytes, 37 relocations, map 2 lines)
    leaf equality 006bbee0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 007f8390: LEAFEQ PASS (89 bytes, 1 relocations, map 1 lines)
    leaf equality 009ed190: LEAFEQ PASS (2266 bytes, 168 relocations, map 2 lines)
    leaf equality 009efff0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 09:36:54 +104s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 09:36:55 +105s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:37:06 +116s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:37:06 +116s
    [step end] 09:37:06 +116s
    steps (s): 0=10 0b=6 0e=0 1=3 1e=1 1b=0 2=2 3=0 3d=6 3b=4 4=13 4b=2 4w=0 4p=0 5=18 6=12 6b=20 7=0 7c=2 7d=4 7b=1 8=11 9=0 10=0 total=116
    KIT_NE3_FIX_1_GATES_PASS
