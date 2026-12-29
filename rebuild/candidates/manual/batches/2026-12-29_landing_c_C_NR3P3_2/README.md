# Landing c_C_NR3P3_2 (2026-12-29): LF, kit C_NR3P3_2 C_NR3P3_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_NR3P3_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009f66a0: LEAFEQ PASS (121 bytes, 2 relocations, map 1 lines)
    leaf equality 009f9ee0: LEAFEQ PASS (143 bytes, 2 relocations, map 3 lines)
    leaf equality 009fa280: LEAFEQ PASS (181 bytes, 3 relocations, map 2 lines)
    leaf equality 009be530: LEAFEQ_DATA_ADDEND +0x2 ?g_bitDepthTable@@3PAHA 0x0129BA48+0 == ?GD3DFormats@@3QBVCD3DFormatInfo@@B 0x0129BA40+8 = 0x0129BA48 LEAFEQ_DATA_ADDEND +0x13 ?g_bitDepthTable@@3PAHA 0x0129BA48+0 == ?GD3DFormats@@3QBVCD3DFormatInfo@@B 0x0129BA40+8 = 0x0129BA48 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 009be530: LEAFEQ PASS (96 bytes, 2 relocations, map 1 lines)
    leaf equality 009e3620: LEAFEQ_DATA_ADDEND +0x3 ?g_formatCursor@@3PAHA 0x0129BA48+0 == ?GD3DFormats@@3QBVCD3DFormatInfo@@B 0x0129BA40+8 = 0x0129BA48 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 009e3620: LEAFEQ PASS (30 bytes, 1 relocations, map 1 lines)
    [step 7b] 12:46:41 +371s
    owner link: 47 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=13; LNK2005 symbols or definers gained 0
    [step 8] 12:46:42 +372s
    moves 36 expected 36
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:46:55 +385s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:46:55 +385s
    [step end] 12:46:55 +385s
    steps (s): 0=20 0b=12 0e=2 1=9 1e=0 1b=0 2=2 2b=2 3=1 3d=124 3b=18 4=25 4c=1 4d=0 4b=5 4w=1 4p=0 5=48 6=11 6b=74 7=0 7c=2 7d=13 7b=1 8=13 9=0 10=0 total=385
    KIT_C_NR3P3_2_GATES_PASS
