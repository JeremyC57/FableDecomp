# Landing cx1_CX1_PKLIST_4 (2026-12-20): LF, kit CX1_PKLIST_4 CX1_PKLIST_4

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_PKLIST_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c0f160: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c2f380: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c2f390: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c2f3a0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c2f590: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c2f6a0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c2f7b0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 02:33:15 +372s
    owner link: 28 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=18; LNK2005 symbols or definers gained 0
    [step 8] 02:33:17 +374s
    moves 36 expected 36
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:33:34 +391s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:33:34 +391s
    [step end] 02:33:34 +391s
    steps (s): 0=10 0b=10 0e=0 1=4 1e=1 1b=0 2=2 3=1 3d=25 3b=34 4=40 4b=0 4w=0 4p=0 5=82 6=20 6b=119 7=2 7c=14 7d=7 7b=2 8=17 9=0 10=0 total=391
    KIT_CX1_PKLIST_4_GATES_PASS
