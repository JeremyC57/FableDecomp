# Landing cx1_CX1_CODASNP_1 (2026-12-20): LF, kit CX1_CODASNP_1 CX1_CODASNP_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_CODASNP_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c43d30: LEAFEQ PASS (176 bytes, 7 relocations, map 4 lines)
    leaf equality 00c436c0: LEAFEQ_DATA_ADDEND +0x35 ?g_pVoiceManager@@3PAVCVoiceManager@@A 0x0143BB5C+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+4 = 0x0143BB5C LEAFEQ_DATA_ADDEND +0x5d ?g_pVoiceManager@@3PAVCVoiceManager@@A 0x0143BB5C+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+4 = 0x0143BB5C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c436c0: LEAFEQ PASS (160 bytes, 4 relocations, map 3 lines)
    leaf equality 00c43e20: LEAFEQ_DATA_ADDEND +0x82 ?g_pVoiceManager@@3PAVCVoiceManager@@A 0x0143BB5C+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+4 = 0x0143BB5C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c43e20: LEAFEQ PASS (153 bytes, 10 relocations, map 8 lines)
    leaf equality 00c43ec0: LEAFEQ_DATA_ADDEND +0x41 ?gResourceManager@@3PAUCResourceManager@@A 0x0143BB5C+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+4 = 0x0143BB5C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c43ec0: LEAFEQ PASS (179 bytes, 9 relocations, map 4 lines)
    [step 7b] 22:30:36 +150s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 22:30:36 +150s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:30:49 +163s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:30:49 +163s
    [step end] 22:30:49 +163s
    steps (s): 0=12 0b=5 0e=0 1=3 1e=1 1b=0 2=2 3=1 3d=40 3b=7 4=12 4b=0 4w=0 4p=0 5=19 6=0 6b=40 7=0 7c=2 7d=5 7b=0 8=13 9=0 10=0 total=163
    KIT_CX1_CODASNP_1_GATES_PASS
