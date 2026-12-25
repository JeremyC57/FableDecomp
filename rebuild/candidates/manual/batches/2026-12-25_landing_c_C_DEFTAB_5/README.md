# Landing c_C_DEFTAB_5 (2026-12-25): LF, kit C_DEFTAB_5 C_DEFTAB_5

Prepared and gated by the agent (`pending/2026-12-23_c/C_DEFTAB_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004d9489: LEAFEQ PASS (34 bytes, 3 relocations, map 2 lines)
    leaf equality 004da7ad: LEAFEQ PASS (36 bytes, 3 relocations, map 1 lines)
    leaf equality 004da7d1: LEAFEQ PASS (34 bytes, 3 relocations, map 2 lines)
    leaf equality 004e0d33: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004E0D33 mod 1 = 0, mod 16 = 3; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004e0d33: LEAFEQ PASS (25 bytes, 1 relocations, map 1 lines)
    leaf equality 004340b0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00434340: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 12:43:12 +205s
    owner link: 30 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:43:13 +206s
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:43:28 +221s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:43:28 +221s
    [step end] 12:43:28 +221s
    steps (s): 0=12 0b=6 0e=0 1=5 1e=0 1b=0 2=4 2b=2 3=2 3d=8 3b=8 4=19 4c=0 4d=0 4b=38 4w=0 4p=0 5=40 6=29 6b=18 7=0 7c=1 7d=12 7b=1 8=15 9=0 10=0 total=221
    KIT_C_DEFTAB_5_GATES_PASS
