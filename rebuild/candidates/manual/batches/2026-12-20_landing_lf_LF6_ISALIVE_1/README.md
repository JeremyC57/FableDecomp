# Landing lf_LF6_ISALIVE_1 (2026-12-20): LF, kit LF6_ISALIVE_1 LF6_ISALIVE_1

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_ISALIVE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 05:24:31 +67s
    [step 7d] 05:24:32 +68s
    leaf equality 00488620: LEAFEQ PASS (196 bytes, 6 relocations, map 3 lines)
    leaf equality 004886f0: LEAFEQ PASS (196 bytes, 6 relocations, map 3 lines)
    leaf equality 00744fb0: LEAFEQ PASS (355 bytes, 14 relocations, map 6 lines)
    leaf equality 008930f0: LEAFEQ PASS (186 bytes, 6 relocations, map 1 lines)
    leaf equality 0097fea0: LEAFEQ PASS (1533 bytes, 61 relocations, map 3 lines)
    [step 7b] 05:24:36 +72s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:24:37 +73s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:24:50 +86s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:24:50 +86s
    [step end] 05:24:50 +86s
    steps (s): 0=14 0b=5 0e=1 1=2 1e=0 1b=1 2=1 3=0 3d=1 3b=0 4=9 4b=0 4w=0 4p=0 5=17 6=1 6b=15 7=0 7c=1 7d=4 7b=1 8=13 9=0 10=0 total=86
    KIT_LF6_ISALIVE_1_GATES_PASS
