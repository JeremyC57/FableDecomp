# Landing a_A_SIZE_2 (2026-12-29): LF, kit A_SIZE_2 A_SIZE_2

Prepared and gated by the agent (`pending/2026-12-29_a/A_SIZE_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004e5c5b: LEAFEQ PASS (6 bytes, 0 relocations, map 1 lines)
    leaf equality 004e5c84: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004E5C84 mod 1 = 0, mod 16 = 4; step-4 grade MATCH = HEAD MATCH (R1c / R1d / R1e, measured)
    leaf equality 004e5c84: LEAFEQ PASS (5 bytes, 1 relocations, map 1 lines)
    leaf equality 004e5f3b: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004E5F3B mod 1 = 0, mod 16 = 11; step-4 grade MATCH = HEAD MATCH (R1c / R1d / R1e, measured)
    leaf equality 004e5f3b: LEAFEQ PASS (6 bytes, 0 relocations, map 1 lines)
    leaf equality 004e6248: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004E6248 mod 1 = 0, mod 16 = 8; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 004e6248: LEAFEQ PASS (16 bytes, 1 relocations, map 1 lines)
    [step 7b] 10:52:08 +415s
    owner link: 206 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:52:09 +416s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:52:22 +429s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:52:22 +429s
    [step end] 10:52:22 +429s
    steps (s): 0=11 0b=26 0e=2 1=12 1e=0 1b=0 2=4 2b=2 3=1 3d=0 3b=1 4=75 4c=0 4d=0 4b=0 4w=0 4p=0 5=198 6=4 6b=3 7=0 7c=1 7d=73 7b=1 8=13 9=0 10=0 total=429
    KIT_A_SIZE_2_GATES_PASS
