# Landing cx1_CX1_CODASALVT_1 (2026-12-20): LF, kit CX1_CODASALVT_1 CX1_CODASALVT_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_CODASALVT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c3f380: LEAFEQ PASS (79 bytes, 7 relocations, map 6 lines)
    leaf equality 00c3f970: LEAFEQ PASS (89 bytes, 7 relocations, map 3 lines)
    leaf equality 00c4d000: LEAFEQ PASS (108 bytes, 9 relocations, map 7 lines)
    leaf equality 00c4d440: LEAFEQ_DATA_ADDEND +0x2a ?g_sharedSlotState@@3JA 0x0139CA10+0 == ?g_SalCaps@@3U_CCAPS@@A 0x0139C988+136 = 0x0139CA10 LEAFEQ_DATA_ADDEND +0x2f ?g_slotStateA@@3JA 0x0139C98C+0 == ?g_SalCaps@@3U_CCAPS@@A 0x0139C988+4 = 0x0139C98C LEAFEQ_DATA_ADDEND +0x5e ?g_slotStateA@@3JA 0x0139C98C+0 == ?g_SalCaps@@3U_CCAPS@@A 0x0139C988+4 = 0x0139C98C LEAFEQ_DATA_ADDEND +0x64 ?g_slotStateB@@3JA 0x0139C9A4+0 == ?g_SalCaps@@3U_CCAPS@@A 0x0139C988+28 = 0x0139C9A4 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c4d440: LEAFEQ PASS (110 bytes, 5 relocations, map 2 lines)
    leaf equality 00c4d4b0: LEAFEQ_DATA_ADDEND +0x2c ?g_sharedSlotState@@3JA 0x0139CA10+0 == ?g_SalCaps@@3U_CCAPS@@A 0x0139C988+136 = 0x0139CA10 LEAFEQ_DATA_ADDEND +0x31 ?g_slotStateB@@3JA 0x0139C9A4+0 == ?g_SalCaps@@3U_CCAPS@@A 0x0139C988+28 = 0x0139C9A4 LEAFEQ_DATA_ADDEND +0x60 ?g_slotStateB@@3JA 0x0139C9A4+0 == ?g_SalCaps@@3U_CCAPS@@A 0x0139C988+28 = 0x0139C9A4 LEAFEQ_DATA_ADDEND +0x66 ?g_slotStateA@@3JA 0x0139C98C+0 == ?g_SalCaps@@3U_CCAPS@@A 0x0139C988+4 = 0x0139C98C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c4d4b0: LEAFEQ PASS (112 bytes, 5 relocations, map 2 lines)
    [step 7b] 22:27:00 +293s
    owner link: 23 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 22:27:01 +294s
    moves 35 expected 35
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:27:13 +306s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:27:13 +306s
    [step end] 22:27:13 +306s
    steps (s): 0=11 0b=10 0e=1 1=5 1e=1 1b=0 2=2 3=0 3d=50 3b=36 4=28 4b=0 4w=0 4p=0 5=47 6=19 6b=67 7=0 7c=5 7d=10 7b=1 8=12 9=0 10=0 total=306
    KIT_CX1_CODASALVT_1_GATES_PASS
