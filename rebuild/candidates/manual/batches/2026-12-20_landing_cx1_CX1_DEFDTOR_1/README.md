# Landing cx1_CX1_DEFDTOR_1 (2026-12-20): LF, kit CX1_DEFDTOR_1 CX1_DEFDTOR_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_DEFDTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00457e03: LEAFEQ PASS (55 bytes, 5 relocations, map 2 lines)
    leaf equality 004583fa: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 00458476: LEAFEQ PASS (81 bytes, 6 relocations, map 1 lines)
    leaf equality 00456795: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00456795 mod 1 = 0, mod 16 = 5; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 00456795: LEAFEQ PASS (38 bytes, 2 relocations, map 1 lines)
    leaf equality 004583bd: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004583BD mod 1 = 0, mod 16 = 13; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004583bd: LEAFEQ PASS (29 bytes, 2 relocations, map 1 lines)
    [step 7b] 01:48:44 +379s
    owner link: 12 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols or definers gained 0
    [step 8] 01:48:45 +380s
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:48:59 +394s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:48:59 +394s
    [step end] 01:48:59 +394s
    steps (s): 0=11 0b=9 0e=1 1=3 1e=1 1b=0 2=2 3=0 3d=22 3b=10 4=20 4b=4 4w=0 4p=0 5=27 6=2 6b=256 7=0 7c=1 7d=9 7b=1 8=14 9=0 10=0 total=394
    KIT_CX1_DEFDTOR_1_GATES_PASS
