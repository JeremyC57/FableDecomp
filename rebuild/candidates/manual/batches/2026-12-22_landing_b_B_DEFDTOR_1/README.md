# Landing b_B_DEFDTOR_1 (2026-12-22): LF, kit B_DEFDTOR_1 B_DEFDTOR_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_DEFDTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0045855a: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 004588a5: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004588A5 mod 1 = 0, mod 16 = 5; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004588a5: LEAFEQ PASS (29 bytes, 2 relocations, map 1 lines)
    leaf equality 004588c6: LEAFEQ PASS (28 bytes, 2 relocations, map 2 lines)
    leaf equality 004588e2: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 0045a117: LEAFEQ PASS (28 bytes, 2 relocations, map 2 lines)
    leaf equality 0045a133: LEAFEQ PASS (33 bytes, 3 relocations, map 2 lines)
    [step 7b] 17:00:08 +174s
    owner link: 30 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols or definers gained 0
    [step 8] 17:00:09 +175s
    moves 29 expected 29
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:00:22 +188s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:00:22 +188s
    [step end] 17:00:22 +188s
    steps (s): 0=12 0b=11 0e=1 1=5 1e=0 1b=1 2=2 3=1 3d=6 3b=14 4=21 4c=1 4b=7 4w=0 4p=0 5=35 6=12 6b=33 7=0 7c=1 7d=11 7b=1 8=13 9=0 10=0 total=188
    KIT_B_DEFDTOR_1_GATES_PASS
