# Landing c_C_SIMVOICE_1 (2026-12-24): LF, kit C_SIMVOICE_1 C_SIMVOICE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_SIMVOICE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0041977d: LEAFEQ PASS (28 bytes, 2 relocations, map 2 lines)
    leaf equality 00455e39: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00455E39 mod 1 = 0, mod 16 = 9; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 00455e39: LEAFEQ PASS (32 bytes, 2 relocations, map 1 lines)
    leaf equality 00455e72: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00455E72 mod 1 = 0, mod 16 = 2; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 00455e72: LEAFEQ PASS (26 bytes, 3 relocations, map 1 lines)
    leaf equality 00455e90: LEAFEQ PASS (28 bytes, 2 relocations, map 2 lines)
    leaf equality 0045c523: LEAFEQ PASS (38 bytes, 3 relocations, map 2 lines)
    [step 7b] 13:25:18 +169s
    owner link: 12 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 13:25:19 +170s
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:25:31 +182s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:25:31 +182s
    [step end] 13:25:31 +182s
    steps (s): 0=11 0b=4 0e=1 1=2 1e=0 1b=1 2=2 2b=1 3=1 3d=12 3b=4 4=14 4c=1 4d=0 4b=50 4w=1 4p=0 5=15 6=6 6b=37 7=0 7c=1 7d=4 7b=1 8=12 9=0 10=0 total=182
    KIT_C_SIMVOICE_1_GATES_PASS
