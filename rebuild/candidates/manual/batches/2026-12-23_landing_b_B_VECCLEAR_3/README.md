# Landing b_B_VECCLEAR_3 (2026-12-23): LF, kit B_VECCLEAR_3 B_VECCLEAR_3

Prepared and gated by the agent (`pending/2026-12-20_b/B_VECCLEAR_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004e70c1: LEAFEQ PASS (14 bytes, 1 relocations, map 1 lines)
    leaf equality 004e711e: LEAFEQ PASS (333 bytes, 2 relocations, map 3 lines)
    leaf equality 004e72c8: LEAFEQ PASS (327 bytes, 2 relocations, map 3 lines)
    leaf equality 004e740f: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004E740F mod 1 = 0, mod 16 = 15; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004e740f: LEAFEQ PASS (14 bytes, 1 relocations, map 1 lines)
    leaf equality 004f962f: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004F962F mod 1 = 0, mod 16 = 15; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004f962f: LEAFEQ PASS (14 bytes, 1 relocations, map 1 lines)
    [step 7b] 04:40:05 +184s
    owner link: 31 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:40:06 +185s
    moves 35 expected 35
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:40:19 +198s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:40:19 +198s
    [step end] 04:40:19 +198s
    steps (s): 0=12 0b=7 0e=1 1=6 1e=1 1b=0 2=4 3=0 3d=23 3b=19 4=23 4c=1 4b=5 4w=0 4p=0 5=36 6=1 6b=31 7=0 7c=2 7d=12 7b=1 8=13 9=0 10=0 total=198
    KIT_B_VECCLEAR_3_GATES_PASS
