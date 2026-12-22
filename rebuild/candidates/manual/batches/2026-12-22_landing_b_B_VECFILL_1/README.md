# Landing b_B_VECFILL_1 (2026-12-22): LF, kit B_VECFILL_1 B_VECFILL_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_VECFILL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00560bb0: LEAFEQ PASS (321 bytes, 15 relocations, map 8 lines)
    leaf equality 00567560: LEAFEQ PASS (101 bytes, 1 relocations, map 1 lines)
    leaf equality 009ccb20: LEAFEQ PASS (156 bytes, 2 relocations, map 2 lines)
    leaf equality 00a5b590: LEAFEQ PASS (76 bytes, 4 relocations, map 2 lines)
    leaf equality 00ac85d0: LEAFEQ PASS (165 bytes, 2 relocations, map 2 lines)
    leaf equality 00826420: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 08:58:30 +93s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 08:58:30 +93s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 08:58:41 +104s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:58:41 +104s
    [step end] 08:58:41 +104s
    steps (s): 0=10 0b=3 0e=0 1=3 1e=0 1b=0 2=2 3=0 3d=5 3b=2 4=10 4b=0 4w=0 4p=0 5=12 6=3 6b=39 7=0 7c=1 7d=3 7b=0 8=11 9=0 10=0 total=104
    KIT_B_VECFILL_1_GATES_PASS
