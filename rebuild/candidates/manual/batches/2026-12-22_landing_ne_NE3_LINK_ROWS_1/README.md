# Landing ne_NE3_LINK_ROWS_1 (2026-12-22): LF, kit NE3_LINK_ROWS_1 NE3_LINK_ROWS_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_LINK_ROWS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0121e000: LEAFEQ PASS (12 bytes, 2 relocations, map 1 lines)
    leaf equality 01223ee0: LEAFEQ PASS (12 bytes, 2 relocations, map 1 lines)
    leaf equality 01224010: LEAFEQ PASS (22 bytes, 4 relocations, map 3 lines)
    leaf equality 01229a10: LEAFEQ PASS (11 bytes, 2 relocations, map 2 lines)
    leaf equality 0122a890: LEAFEQ PASS (57 bytes, 6 relocations, map 2 lines)
    leaf equality 009e9fd0: LEAFEQ_DATA_ADDEND +0xa ?g_FableProgressDisplayReference_013CAA3C@@3PAUFableReferenceCount@@A 0x013CAA3C+0 == ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A 0x013CAA38+4 = 0x013CAA3C LEAFEQ_DATA_ADDEND +0x19 ?g_FableProgressDisplayReference_013CAA3C@@3PAUFableReferenceCount@@A 0x013CAA3C+0 == ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A 0x013CAA38+4 = 0x013CAA3C LEAFEQ_DATA_ADDEND +0x29 ?g_FableProgressDisplayReference_013CAA3C@@3PAUFableReferenceCount@@A 0x013CAA3C+0 == ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A 0x013CAA38+4 = 0x013CAA3C LEAFEQ_DATA_ADDEND +0x39 ?g_FableProgressDisplayReference_013CAA3C@@3PAUFableReferenceCount@@A 0x013CAA3C+0 == ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A 0x013CAA38+4 = 0x013CAA3C LEAFEQ_DATA_ADDEND +0x52 ?g_FableProgressDisplayReference_013CAA3C@@3PAUFableReferenceCount@@A 0x013CAA3C+0 == ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A 0x013CAA38+4 = 0x013CAA3C LEAFEQ_DATA_ADDEND +0x63 ?g_FableProgressDisplayReference_013CAA3C@@3PAUFableReferenceCount@@A 0x013CAA3C+0 == ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A 0x013CAA38+4 = 0x013CAA3C LEAFEQ_DATA_ADDEND +0x7a ?g_FableProgressDisplayReference_013CAA3C@@3PAUFableReferenceCount@@A 0x013CAA3C+0 == ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A 0x013CAA38+4 = 0x013CAA3C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 009e9fd0: LEAFEQ PASS (133 bytes, 12 relocations, map 2 lines)
    [step 7b] 23:27:09 +444s
    owner link: 20 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 23:27:10 +445s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:27:22 +457s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:27:22 +457s
    [step end] 23:27:22 +457s
    steps (s): 0=248 0b=12 0e=1 1=32 1e=1 1b=0 2=2 3=1 3d=52 3b=4 4=22 4c=2 4b=15 4w=0 4p=0 5=22 6=6 6b=15 7=0 7c=4 7d=4 7b=1 8=12 9=0 10=0 total=457
    KIT_NE3_LINK_ROWS_1_GATES_PASS
