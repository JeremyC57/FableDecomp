# Landing c_C_DEFTAB_3G (2026-12-26): LF, kit C_DEFTAB_3G C_DEFTAB_3G

Prepared and gated by the agent (`pending/2026-12-23_c/C_DEFTAB_3G/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004eba84: LEAFEQ PASS (44 bytes, 4 relocations, map 3 lines)
    leaf equality 004ebb00: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 004ebbf2: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004EBBF2 mod 1 = 0, mod 16 = 2; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004ebbf2: LEAFEQ PASS (31 bytes, 2 relocations, map 3 lines)
    leaf equality 006773f0: LEAFEQ PASS (232 bytes, 16 relocations, map 2 lines)
    leaf equality 00458017: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 00473496: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    [step 7b] 04:15:45 +419s
    owner link: 68 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 04:15:46 +420s
    moves 46 expected 46
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:15:59 +433s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:15:59 +433s
    [step end] 04:15:59 +433s
    steps (s): 0=12 0b=11 0e=1 1=10 1e=1 1b=0 2=2 2b=2 3=1 3d=32 3b=18 4=38 4c=1 4d=0 4b=52 4w=0 4p=0 5=104 6=51 6b=60 7=0 7c=2 7d=20 7b=1 8=13 9=0 10=0 total=433
    KIT_C_DEFTAB_3G_GATES_PASS
