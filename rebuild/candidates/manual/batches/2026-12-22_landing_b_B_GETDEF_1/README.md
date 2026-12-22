# Landing b_B_GETDEF_1 (2026-12-22): LF, kit B_GETDEF_1 B_GETDEF_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_GETDEF_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00513160: LEAFEQ PASS (108 bytes, 1 relocations, map 1 lines)
    leaf equality 006cc6b0: LEAFEQ PASS (321 bytes, 11 relocations, map 2 lines)
    leaf equality 00836260: LEAFEQ PASS (539 bytes, 27 relocations, map 1 lines)
    leaf equality 00894500: LEAFEQ PASS (466 bytes, 23 relocations, map 1 lines)
    leaf equality 0089f4a0: LEAFEQ PASS (1134 bytes, 57 relocations, map 1 lines)
    leaf equality 00cde280: LEAFEQ PASS (104 bytes, 1 relocations, map 1 lines)
    leaf equality 00ec2240: LEAFEQ PASS (735 bytes, 43 relocations, map 2 lines)
    [step 7b] 10:31:43 +98s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 10:31:44 +99s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:31:56 +111s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:31:56 +111s
    [step end] 10:31:56 +111s
    steps (s): 0=10 0b=3 0e=1 1=3 1e=0 1b=1 2=1 3=1 3d=10 3b=2 4=11 4b=0 4w=0 4p=0 5=14 6=4 6b=30 7=0 7c=2 7d=4 7b=1 8=12 9=0 10=0 total=111
    KIT_B_GETDEF_1_GATES_PASS
