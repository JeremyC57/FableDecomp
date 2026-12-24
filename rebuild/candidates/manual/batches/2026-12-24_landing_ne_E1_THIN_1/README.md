# Landing ne_E1_THIN_1 (2026-12-24): LF, kit E1_THIN_1 E1_THIN_1

Prepared and gated by the agent (`pending/2026-12-22_ne/E1_THIN_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01229370: LEAFEQ PASS (17 bytes, 2 relocations, map 2 lines)
    leaf equality 0122a310: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 0122a320: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 0122a330: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 0122a340: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 0122a350: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 0122a360: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    [step 7b] 00:14:55 +226s
    owner link: 39 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=30; LNK2005 symbols or definers gained 0
    [step 8] 00:14:56 +227s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:15:11 +242s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:15:11 +242s
    [step end] 00:15:11 +242s
    steps (s): 0=10 0b=16 0e=1 1=6 1e=0 1b=1 2=2 2b=2 3=1 3d=3 3b=2 4=49 4c=1 4d=0 4b=0 4w=0 4p=0 5=70 6=14 6b=17 7=0 7c=11 7d=19 7b=1 8=15 9=0 10=0 total=242
    KIT_E1_THIN_1_GATES_PASS
