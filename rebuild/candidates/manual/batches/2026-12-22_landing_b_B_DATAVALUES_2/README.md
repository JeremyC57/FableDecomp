# Landing b_B_DATAVALUES_2 (2026-12-22): LF, kit B_DATAVALUES_2 B_DATAVALUES_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_DATAVALUES_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c90d40: LEAFEQ PASS (29 bytes, 2 relocations, map 2 lines)
    leaf equality 00c90d60: LEAFEQ PASS (370 bytes, 23 relocations, map 2 lines)
    leaf equality 00c9dd40: LEAFEQ PASS (29 bytes, 2 relocations, map 2 lines)
    leaf equality 00c9dd60: LEAFEQ PASS (1308 bytes, 14 relocations, map 2 lines)
    leaf equality 00c9e280: LEAFEQ PASS (541 bytes, 2 relocations, map 2 lines)
    leaf equality 00c9ef70: LEAFEQ PASS (29 bytes, 2 relocations, map 2 lines)
    leaf equality 00c9ef90: LEAFEQ PASS (2346 bytes, 54 relocations, map 2 lines)
    [step 7b] 21:15:23 +113s
    owner link: 21 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=4; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 21:15:24 +114s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:15:35 +125s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:15:35 +125s
    [step end] 21:15:35 +125s
    steps (s): 0=11 0b=5 0e=1 1=4 1e=1 1b=0 2=2 3=0 3d=20 3b=4 4=14 4c=1 4b=0 4w=0 4p=0 5=22 6=2 6b=19 7=0 7c=2 7d=5 7b=1 8=11 9=0 10=0 total=125
    KIT_B_DATAVALUES_2_GATES_PASS
