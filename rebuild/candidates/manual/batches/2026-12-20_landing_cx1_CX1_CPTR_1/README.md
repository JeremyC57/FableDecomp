# Landing cx1_CX1_CPTR_1 (2026-12-20): LF, kit CX1_CPTR_1 CX1_CPTR_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_CPTR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 00:31:42 +533s
    leaf equality 005c1981: LEAFEQ PASS (21 bytes, 2 relocations, map 2 lines)
    leaf equality 007320e0: LEAFEQ PASS (480 bytes, 26 relocations, map 3 lines)
    leaf equality 007323d0: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 009a4490: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 00b433c0: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 005c1e91: LEAFEQ PASS (59 bytes, 3 relocations, map 1 lines)
    [step 7b] 00:31:45 +536s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 00:31:46 +537s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:31:57 +548s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:31:57 +548s
    [step end] 00:31:57 +548s
    steps (s): 0=10 0b=7 0e=1 1=3 1e=0 1b=1 2=1 3=1 3d=178 3b=16 4=13 4b=3 4w=0 4p=0 5=25 6=1 6b=268 7=0 7c=4 7d=3 7b=1 8=11 9=0 10=0 total=548
    KIT_CX1_CPTR_1_GATES_PASS
