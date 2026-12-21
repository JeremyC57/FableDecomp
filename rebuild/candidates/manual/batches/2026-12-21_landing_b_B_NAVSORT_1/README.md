# Landing b_B_NAVSORT_1 (2026-12-21): LF, kit B_NAVSORT_1 B_NAVSORT_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_NAVSORT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a7f1a0: LEAFEQ PASS (172 bytes, 1 relocations, map 2 lines)
    leaf equality 00a7fba0: LEAFEQ PASS (131 bytes, 0 relocations, map 1 lines)
    leaf equality 00a7fcb0: LEAFEQ PASS (131 bytes, 0 relocations, map 1 lines)
    leaf equality 00a80000: LEAFEQ PASS (88 bytes, 1 relocations, map 2 lines)
    leaf equality 00a80080: LEAFEQ PASS (88 bytes, 1 relocations, map 2 lines)
    leaf equality 00a828c0: LEAFEQ PASS (160 bytes, 3 relocations, map 4 lines)
    leaf equality 00a829e0: LEAFEQ PASS (160 bytes, 3 relocations, map 4 lines)
    [step 7b] 00:38:23 +540s
    owner link: 10 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:38:24 +541s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:38:36 +553s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:38:36 +553s
    [step end] 00:38:36 +553s
    steps (s): 0=11 0b=4 0e=1 1=3 1e=0 1b=1 2=1 3=1 3d=203 3b=14 4=9 4b=0 4w=1 4p=0 5=20 6=0 6b=264 7=0 7c=0 7d=6 7b=1 8=12 9=0 10=0 total=553
    KIT_B_NAVSORT_1_GATES_PASS
