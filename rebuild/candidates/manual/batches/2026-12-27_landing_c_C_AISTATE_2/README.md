# Landing c_C_AISTATE_2 (2026-12-27): LF, kit C_AISTATE_2 C_AISTATE_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_AISTATE_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00900a2e: LEAFEQ PASS (35 bytes, 4 relocations, map 1 lines)
    leaf equality 00900a51: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 00902885: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 00903079: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 009032e0: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 0095ede0: LEAFEQ_DATA_ADDEND +0x9 ?g_dbgtable@@3PAUElem40@@A 0x013BB768+0 == ?Behaviours@CAIStateGroup_OpinionReactionRoot@@0QBVCOpinionReactionBehaviour@@B 0x013BB748+32 = 0x013BB768 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 0095ede0: LEAFEQ PASS (14 bytes, 1 relocations, map 1 lines)
    [step 7b] 10:31:49 +339s
    owner link: 73 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=20; LNK2005 symbols or definers gained 0
    [step 8] 10:31:51 +341s
    moves 32 expected 32
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:32:02 +352s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:32:02 +352s
    [step end] 10:32:02 +352s
    steps (s): 0=17 0b=10 0e=1 1=8 1e=0 1b=1 2=2 2b=2 3=1 3d=10 3b=16 4=32 4c=1 4d=0 4b=4 4w=1 4p=0 5=75 6=70 6b=66 7=0 7c=1 7d=20 7b=2 8=11 9=0 10=0 total=352
    KIT_C_AISTATE_2_GATES_PASS
