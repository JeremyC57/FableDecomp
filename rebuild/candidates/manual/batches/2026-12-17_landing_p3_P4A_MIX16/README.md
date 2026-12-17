# Landing p3_P4A_MIX16 (2026-12-17): PLAN5, kit P4A_MIX16 P4A_MIX16

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4A_MIX16/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00908f20: LEAFEQ PASS (188 bytes, 10 relocations, map 2 lines)
    leaf equality 00668d90: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 004e959d: LEAFEQ PASS (88 bytes, 7 relocations, map 1 lines)
    leaf equality 004ea2bb: LEAFEQ PASS (14 bytes, 1 relocations, map 2 lines)
    leaf equality 004715ab: LEAFEQ PASS (442 bytes, 33 relocations, map 2 lines)
    leaf equality 004ec85a: LEAFEQ PASS (104 bytes, 5 relocations, map 2 lines)
    [step 7b] 14:51:49 +510s
    owner link: 15 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 14:51:50 +511s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 14:52:00 +521s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:52:00 +521s
    [step end] 14:52:00 +521s
    steps (s): 0=9 0b=3 0e=0 1=4 1e=0 1b=1 2=1 3=1 3d=213 3b=3 4=12 4b=0 4w=0 4p=0 5=27 6=3 6b=228 7=0 7c=0 7d=4 7b=1 8=10 9=0 10=0 total=522
    KIT_P4A_MIX16_GATES_PASS
