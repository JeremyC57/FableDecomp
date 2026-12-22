# Landing b_B_LINKREPAIR_1 (2026-12-22): LF, kit B_LINKREPAIR_1 B_LINKREPAIR_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_LINKREPAIR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 23:36:02 +54s
    leaf equality 00c6bdc0: LEAFEQ PASS (146 bytes, 11 relocations, map 2 lines)
    leaf equality 00c6be60: LEAFEQ PASS (226 bytes, 11 relocations, map 4 lines)
    leaf equality 00c33770: LEAFEQ_DATA_ADDEND +0x10 ?g_record_0143bc18@@3UCStaticRecord_0143bc18@@A 0x0143BC18+4 == _g_pFilterLib 0x0143BC1C+0 = 0x0143BC1C LEAFEQ_DATA_ADDEND +0x15 ?g_record_0143bc18@@3UCStaticRecord_0143bc18@@A 0x0143BC18+8 == _g_pFilterLibHeadphones 0x0143BC20+0 = 0x0143BC20 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c33770: LEAFEQ PASS (26 bytes, 4 relocations, map 3 lines)
    leaf equality 00c400d0: LEAFEQ_DATA_ADDEND +0x1f ?g_record_0143bc18@@3UCStaticRecord_0143bc18@@A 0x0143BC18+8 == _g_pFilterLibHeadphones 0x0143BC20+0 = 0x0143BC20 LEAFEQ_DATA_ADDEND +0x5f ?g_record_0143bc18@@3UCStaticRecord_0143bc18@@A 0x0143BC18+4 == _g_pFilterLib 0x0143BC1C+0 = 0x0143BC1C ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00c400d0: LEAFEQ PASS (256 bytes, 14 relocations, map 8 lines)
    [step 7b] 23:36:04 +56s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 23:36:05 +57s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:36:17 +69s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:36:17 +69s
    [step end] 23:36:17 +69s
    steps (s): 0=11 0b=3 0e=1 1=3 1e=1 1b=0 2=1 3=1 3d=5 3b=2 4=6 4c=1 4b=1 4w=1 4p=0 5=8 6=0 6b=8 7=0 7c=1 7d=2 7b=1 8=12 9=0 10=0 total=69
    KIT_B_LINKREPAIR_1_GATES_PASS
