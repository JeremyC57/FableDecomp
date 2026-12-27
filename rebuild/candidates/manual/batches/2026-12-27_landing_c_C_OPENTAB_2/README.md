# Landing c_C_OPENTAB_2 (2026-12-27): LF, kit C_OPENTAB_2 C_OPENTAB_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_OPENTAB_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004ecafd: LEAFEQ PASS (80 bytes, 8 relocations, map 2 lines)
    leaf equality 004edfdc: LEAFEQ PASS (347 bytes, 10 relocations, map 1 lines)
    leaf equality 004f9d15: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004F9D15 mod 1 = 0, mod 16 = 5; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d, measured)
    leaf equality 004f9d15: LEAFEQ PASS (29 bytes, 2 relocations, map 1 lines)
    leaf equality 00632ff0: LEAFEQ PASS (509 bytes, 12 relocations, map 1 lines)
    leaf equality 006b2a70: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 006b2ad0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 19:23:08 +951s
    owner link: 67 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 19:23:09 +952s
    moves 35 expected 35
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:23:21 +964s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:23:21 +964s
    [step end] 19:23:21 +964s
    steps (s): 0=11 0b=10 0e=1 1=8 1e=1 1b=0 2=3 2b=3 3=1 3d=182 3b=16 4=45 4c=0 4d=0 4b=432 4w=0 4p=0 5=94 6=59 6b=59 7=0 7c=1 7d=24 7b=1 8=12 9=0 10=0 total=964
    KIT_C_OPENTAB_2_GATES_PASS
