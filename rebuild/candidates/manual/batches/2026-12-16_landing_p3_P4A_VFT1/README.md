# Landing p3_P4A_VFT1 (2026-12-16): PLAN4, kit P4A_VFT1 P4A_VFT1

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4A_VFT1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0064d2fd: LEAFEQ PASS (28 bytes, 2 relocations, map 3 lines)
    leaf equality 0064d319: LEAFEQ PASS (28 bytes, 2 relocations, map 3 lines)
    leaf equality 0064d36d: LEAFEQ PASS (28 bytes, 2 relocations, map 3 lines)
    leaf equality 00656ba2: LEAFEQ PASS (50 bytes, 2 relocations, map 3 lines)
    leaf equality 00656bd8: LEAFEQ PASS (50 bytes, 2 relocations, map 3 lines)
    leaf equality 00656c0a: LEAFEQ PASS (46 bytes, 2 relocations, map 3 lines)
    [step 7b] 13:11:31 +201s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 13:11:32 +202s
    moves 13 expected 13
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 6
    [step 9] 13:11:45 +215s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:11:45 +215s
    [step end] 13:11:45 +215s
    steps (s): 0=11 0b=5 0e=1 1=3 1e=0 1b=1 2=2 3=1 3d=84 3b=5 4=13 4b=4 4w=0 5=17 6=9 6b=40 7=0 7c=0 7d=4 7b=1 8=13 9=0 10=0 total=215
    KIT_P4A_VFT1_GATES_PASS
