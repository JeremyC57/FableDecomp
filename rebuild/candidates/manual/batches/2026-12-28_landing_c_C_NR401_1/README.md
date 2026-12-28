# Landing c_C_NR401_1 (2026-12-28): LF, kit C_NR401_1 C_NR401_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_NR401_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00825b80: LEAFEQ PASS (255 bytes, 4 relocations, map 3 lines)
    leaf equality 00827350: LEAFEQ PASS (80 bytes, 3 relocations, map 3 lines)
    leaf equality 00827830: LEAFEQ PASS (25 bytes, 1 relocations, map 2 lines)
    leaf equality 00884660: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 009431e0: LEAFEQ PASS (220 bytes, 6 relocations, map 5 lines)
    leaf equality 009432c0: LEAFEQ PASS (1198 bytes, 56 relocations, map 2 lines)
    leaf equality 00946380: LEAFEQ PASS (116 bytes, 4 relocations, map 5 lines)
    [step 7b] 22:40:23 +276s
    owner link: 35 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 22:40:24 +277s
    moves 39 expected 39
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:40:38 +291s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:40:38 +291s
    [step end] 22:40:38 +291s
    steps (s): 0=16 0b=11 0e=5 1=7 1e=1 1b=0 2=4 2b=2 3=1 3d=51 3b=18 4=22 4c=0 4d=1 4b=2 4w=0 4p=0 5=43 6=8 6b=67 7=0 7c=2 7d=14 7b=1 8=14 9=0 10=0 total=291
    KIT_C_NR401_1_GATES_PASS
