# Landing a_C_ONE_12D (2027-01-01): LF, kit C_ONE_12D C_ONE_12D

Prepared and gated by the agent (`pending/2027-01-01_a/C_ONE_12D/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00ebcf70: LEAFEQ PASS (5572 bytes, 350 relocations, map 1 lines)
    leaf equality 00ed7a40: LEAFEQ PASS (546 bytes, 23 relocations, map 1 lines)
    leaf equality 0059b79a: LEAFEQ PASS (897 bytes, 86 relocations, map 1 lines)
    leaf equality 009a0b00: LEAFEQ PASS (25 bytes, 3 relocations, map 1 lines)
    leaf equality 009a0b30: LEAFEQ PASS (46 bytes, 4 relocations, map 1 lines)
    leaf equality 008fc430: LEAFEQ_DATA_ADDEND +0x146 ?g_ZAxis@@3VC3DVector@@B 0x013893D0+0 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+36 = 0x013893D0 LEAFEQ_DATA_ADDEND +0x157 ?g_ZAxis@@3VC3DVector@@B 0x013893D0+4 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+40 = 0x013893D4 LEAFEQ_DATA_ADDEND +0x168 ?g_ZAxis@@3VC3DVector@@B 0x013893D0+8 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+44 = 0x013893D8 LEAFEQ_DATA_ADDEND +0x19f ?g_XAxis@@3VC3DVector@@B 0x013893B8+0 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+12 = 0x013893B8 LEAFEQ_DATA_ADDEND +0x1b0 ?g_XAxis@@3VC3DVector@@B 0x013893B8+4 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+16 = 0x013893BC LEAFEQ_DATA_ADDEND +0x1c1 ?g_XAxis@@3VC3DVector@@B 0x013893B8+8 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+20 = 0x013893C0 LEAFEQ_DATA_ADDEND +0x226 ?g_YAxis@@3VC3DVector@@B 0x013893C4+0 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+24 = 0x013893C4 LEAFEQ_DATA_ADDEND +0x233 ?g_YAxis@@3VC3DVector@@B 0x013893C4+4 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+28 = 0x013893C8 LEAFEQ_DATA_ADDEND +0x240 ?g_YAxis@@3VC3DVector@@B 0x013893C4+8 == ?UnitSet@?A0x@@3QBVC3DVector@@B 0x013893AC+32 = 0x013893CC ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 008fc430: LEAFEQ PASS (876 bytes, 24 relocations, map 1 lines)
    [step 7b] 03:00:23 +454s
    owner link: 76 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=31; LNK2005 symbols or definers gained 0
    [step 8] 03:00:25 +456s
    moves 36 expected 36
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:00:36 +467s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:00:36 +467s
    [step end] 03:00:36 +467s
    steps (s): 0=18 0b=23 0e=2 1=13 1e=1 1b=0 2=4 2b=2 3=1 3d=27 3b=2 4=55 4c=0 4d=1 4b=3 4w=0 4p=0 5=106 6=10 6b=164 7=0 7c=5 7d=16 7b=2 8=11 9=0 10=0 total=467
    KIT_C_ONE_12D_GATES_PASS
