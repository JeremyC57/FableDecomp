# Landing c_C_ONE_07 (2026-12-30): LF, kit C_ONE_07 C_ONE_07

Prepared and gated by the agent (`pending/2026-12-23_c/C_ONE_07/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b98560: LEAFEQ PASS (40 bytes, 3 relocations, map 2 lines)
    leaf equality 004e32a6: LEAFEQ PASS (28 bytes, 2 relocations, map 1 lines)
    leaf equality 004ead02: LEAFEQ PASS (5 bytes, 1 relocations, map 1 lines)
    leaf equality 00581bde: LEAFEQ_DATA_ADDEND +0x7 ?g_itemButtonTable_last@@3PAUEntry@@A 0x013B8B44+0 == ?ContextSensitivePreferredItems@CTCInventory@@0V?$vector@VCContextSensitiveItem@CTCInventory@@V?$allocator@VCContextSensitiveItem@CTCInventory@@@std@@@std@@A 0x013B8B40+4 = 0x013B8B44 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00581bde: LEAFEQ PASS (32 bytes, 2 relocations, map 2 lines)
    leaf equality 00581bfe: LEAFEQ_DATA_ADDEND +0x7 ?g_itemButtonEnd@@3PAUItemButtonEntry@@A 0x013B8B44+0 == ?ContextSensitivePreferredItems@CTCInventory@@0V?$vector@VCContextSensitiveItem@CTCInventory@@V?$allocator@VCContextSensitiveItem@CTCInventory@@@std@@@std@@A 0x013B8B40+4 = 0x013B8B44 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 00581bfe: LEAFEQ PASS (32 bytes, 2 relocations, map 2 lines)
    [step 7b] 08:23:25 +916s
    owner link: 160 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=7; LNK2005 symbols or definers gained 0
    [step 8] 08:23:27 +918s
    moves 172 expected 172
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:23:39 +930s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:23:39 +930s
    [step end] 08:23:39 +930s
    steps (s): 0=11 0b=29 0e=3 1=16 1e=0 1b=2 2=8 2b=3 3=1 3d=182 3b=11 4=63 4c=1 4d=0 4b=211 4w=0 4p=0 5=181 6=22 6b=122 7=0 7c=5 7d=44 7b=2 8=12 9=0 10=0 total=930
    KIT_C_ONE_07_GATES_PASS
