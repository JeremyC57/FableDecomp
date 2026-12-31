# Landing c_C_ONE_13 (2026-12-31): LF, kit C_ONE_13 C_ONE_13

Prepared and gated by the agent (`pending/2026-12-23_c/C_ONE_13/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0085ad30: LEAFEQ PASS (125 bytes, 4 relocations, map 2 lines)
    leaf equality 00867f60: LEAFEQ_DATA_ADDEND +0x3b ?g_DefaultAnimComponents@@3VCAnimComponentMap@@A 0x013B8C30+8 == ?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A 0x013B8C38+0 = 0x013B8C38 LEAFEQ_DATA_ADDEND +0x46 ?g_DefaultAnimComponents@@3VCAnimComponentMap@@A 0x013B8C30+12 == ?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A 0x013B8C38+4 = 0x013B8C3C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00867f60: LEAFEQ PASS (125 bytes, 4 relocations, map 2 lines)
    leaf equality 00867fe0: LEAFEQ_DATA_ADDEND +0x3b ?g_DefaultAnimComponents@@3VCAnimComponentMap@@A 0x013B8C30+8 == ?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A 0x013B8C38+0 = 0x013B8C38 LEAFEQ_DATA_ADDEND +0x46 ?g_DefaultAnimComponents@@3VCAnimComponentMap@@A 0x013B8C30+12 == ?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A 0x013B8C38+4 = 0x013B8C3C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00867fe0: LEAFEQ PASS (125 bytes, 4 relocations, map 2 lines)
    leaf equality 008c7b30: LEAFEQ_DATA_ADDEND +0x3b ?g_DefaultAnimComponents@@3VCAnimComponentMap@@A 0x013B8C30+8 == ?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A 0x013B8C38+0 = 0x013B8C38 LEAFEQ_DATA_ADDEND +0x46 ?g_DefaultAnimComponents@@3VCAnimComponentMap@@A 0x013B8C30+12 == ?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A 0x013B8C38+4 = 0x013B8C3C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 008c7b30: LEAFEQ PASS (125 bytes, 4 relocations, map 2 lines)
    [step 7b] 02:26:44 +707s
    owner link: 71 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 02:26:46 +709s
    moves 43 expected 43
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:26:59 +722s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:26:59 +722s
    [step end] 02:26:59 +722s
    steps (s): 0=22 0b=22 0e=1 1=9 1e=1 1b=0 2=3 2b=3 3=1 3d=124 3b=2 4=50 4c=1 4d=0 4b=44 4w=0 4p=0 5=102 6=21 6b=269 7=0 7c=8 7d=22 7b=2 8=13 9=0 10=0 total=722
    KIT_C_ONE_13_GATES_PASS
