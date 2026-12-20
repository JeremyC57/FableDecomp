# Landing b_B_BANKSTATEGDEL_1 (2026-12-20): LF, kit B_BANKSTATEGDEL_1 B_BANKSTATEGDEL_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_BANKSTATEGDEL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 12:32:27 +103s
    [step 7d] 12:32:27 +103s
    leaf equality 00a00920: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    leaf equality 00a61f70: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    leaf equality 00b2d330: LEAFEQ PASS (1723 bytes, 57 relocations, map 1 lines)
    leaf equality 00b3ff70: LEAFEQ PASS (142 bytes, 7 relocations, map 1 lines)
    leaf equality 00b43b30: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    [step 7b] 12:32:32 +108s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:32:32 +108s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:32:43 +119s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:32:43 +119s
    [step end] 12:32:43 +119s
    steps (s): 0=10 0b=4 0e=1 1=3 1e=0 1b=0 2=1 3=1 3d=1 3b=4 4=12 4b=2 4w=0 4p=0 5=11 6=4 6b=47 7=0 7c=0 7d=5 7b=0 8=11 9=0 10=0 total=119
    KIT_B_BANKSTATEGDEL_1_GATES_PASS
