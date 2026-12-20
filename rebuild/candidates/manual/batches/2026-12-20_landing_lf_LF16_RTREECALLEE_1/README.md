# Landing lf_LF16_RTREECALLEE_1 (2026-12-20): LF, kit LF16_RTREECALLEE_1 LF16_RTREECALLEE_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF16_RTREECALLEE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 19:42:28 +391s
    leaf equality 00566110: LEAFEQ PASS (51 bytes, 2 relocations, map 1 lines)
    leaf equality 00567740: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00567ef0: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 0079eec0: LEAFEQ PASS (51 bytes, 2 relocations, map 1 lines)
    leaf equality 0079f2e0: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 0079f450: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    [step 7b] 19:42:33 +396s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 19:42:33 +396s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:42:46 +409s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:42:46 +409s
    [step end] 19:42:46 +409s
    steps (s): 0=10 0b=3 0e=1 1=2 1e=0 1b=1 2=1 3=1 3d=16 3b=8 4=7 4b=0 4w=0 4p=1 5=13 6=0 6b=326 7=0 7c=0 7d=5 7b=0 8=13 9=0 10=0 total=409
    KIT_LF16_RTREECALLEE_1_GATES_PASS
