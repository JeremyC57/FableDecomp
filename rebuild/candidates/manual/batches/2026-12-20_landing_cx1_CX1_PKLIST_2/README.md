# Landing cx1_CX1_PKLIST_2 (2026-12-20): LF, kit CX1_PKLIST_2 CX1_PKLIST_2

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_PKLIST_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 03:47:02 +231s
    leaf equality 00c0ef80: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c0f270: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c15160: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c15380: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c30ab0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c30bb0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 03:47:05 +234s
    owner link: 21 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=15; LNK2005 symbols or definers gained 0
    [step 8] 03:47:06 +235s
    moves 27 expected 27
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:47:16 +245s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:47:16 +245s
    [step end] 03:47:16 +245s
    steps (s): 0=10 0b=9 0e=0 1=6 1e=0 1b=1 2=2 3=0 3d=24 3b=24 4=17 4b=0 4w=0 4p=0 5=38 6=11 6b=81 7=1 7c=7 7d=3 7b=1 8=10 9=0 10=0 total=245
    KIT_CX1_PKLIST_2_GATES_PASS
