# Landing c_C_DEFTAB_4F (2026-12-25): LF, kit C_DEFTAB_4F C_DEFTAB_4F

Prepared and gated by the agent (`pending/2026-12-23_c/C_DEFTAB_4F/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004e3970: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 004e3c0e: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004E3C0E mod 1 = 0, mod 16 = 14; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004e3c0e: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 004e3c52: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 004e3f65: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004E3F65 mod 1 = 0, mod 16 = 5; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004e3f65: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 004e3fb4: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    [step 7b] 18:32:56 +370s
    owner link: 95 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 18:32:57 +371s
    moves 49 expected 49
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:33:13 +387s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:33:13 +387s
    [step end] 18:33:13 +387s
    steps (s): 0=12 0b=14 0e=1 1=12 1e=0 1b=0 2=4 2b=2 3=1 3d=8 3b=18 4=40 4c=1 4d=0 4b=3 4w=0 4p=0 5=136 6=63 6b=22 7=0 7c=13 7d=19 7b=1 8=16 9=0 10=0 total=387
    KIT_C_DEFTAB_4F_GATES_PASS
