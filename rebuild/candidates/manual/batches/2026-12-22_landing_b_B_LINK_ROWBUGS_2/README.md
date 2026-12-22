# Landing b_B_LINK_ROWBUGS_2 (2026-12-22): LF, kit B_LINK_ROWBUGS_2 B_LINK_ROWBUGS_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_LINK_ROWBUGS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 14:50:13 +79s
    leaf equality 0092c520: LEAFEQ PASS (64 bytes, 3 relocations, map 1 lines)
    leaf equality 0092da20: LEAFEQ PASS (1802 bytes, 106 relocations, map 3 lines)
    leaf equality 0092e7e0: LEAFEQ PASS (34 bytes, 2 relocations, map 1 lines)
    leaf equality 0092e810: LEAFEQ PASS (127 bytes, 8 relocations, map 1 lines)
    leaf equality 00c174a0: LEAFEQ PASS (406 bytes, 32 relocations, map 16 lines)
    [step 7b] 14:50:17 +83s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 14:50:18 +84s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 14:50:29 +95s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:50:29 +95s
    [step end] 14:50:29 +95s
    steps (s): 0=15 0b=4 0e=1 1=6 1e=0 1b=1 2=1 3=0 3d=1 3b=0 4=18 4b=0 4w=0 4p=0 5=12 6=4 6b=14 7=0 7c=1 7d=4 7b=1 8=11 9=0 10=0 total=95
    KIT_B_LINK_ROWBUGS_2_GATES_PASS
