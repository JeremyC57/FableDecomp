# Landing ne_NE3_CODA_ENV_1 (2026-12-22): LF, kit NE3_CODA_ENV_1 NE3_CODA_ENV_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_CODA_ENV_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c3dde0: LEAFEQ PASS (291 bytes, 20 relocations, map 8 lines)
    leaf equality 01214f60: LEAFEQ PASS (79 bytes, 7 relocations, map 6 lines)
    leaf equality 01215040: LEAFEQ PASS (291 bytes, 20 relocations, map 8 lines)
    leaf equality 00c40750: LEAFEQ_DATA_ADDEND +0x5 ?g_pManager_0143bb5c@@3PAUCManager_00c3e730@@A 0x0143BB5C+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+4 = 0x0143BB5C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c40750: LEAFEQ PASS (173 bytes, 3 relocations, map 2 lines)
    leaf equality 00c40800: LEAFEQ_DATA_ADDEND +0xc ?g_pManager_0143bb5c@@3PAUCManager_00c3e730@@A 0x0143BB5C+0 == ?CODA@@3VCCodaContext@@A 0x0143BB58+4 = 0x0143BB5C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c40800: LEAFEQ PASS (41 bytes, 3 relocations, map 3 lines)
    [step 7b] 20:09:52 +441s
    owner link: 15 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 20:09:53 +442s
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:10:07 +456s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:10:07 +456s
    [step end] 20:10:07 +456s
    steps (s): 0=10 0b=8 0e=0 1=8 1e=0 1b=1 2=2 3=0 3d=7 3b=8 4=23 4c=0 4b=318 4w=0 4p=0 5=15 6=7 6b=26 7=0 7c=3 7d=4 7b=1 8=14 9=0 10=0 total=456
    KIT_NE3_CODA_ENV_1_GATES_PASS
