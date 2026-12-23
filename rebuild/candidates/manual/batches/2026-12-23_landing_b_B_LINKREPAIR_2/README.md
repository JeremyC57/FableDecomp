# Landing b_B_LINKREPAIR_2 (2026-12-23): LF, kit B_LINKREPAIR_2 B_LINKREPAIR_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_LINKREPAIR_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00f3a5d0: LEAFEQ PASS (318 bytes, 4 relocations, map 2 lines)
    leaf equality 00f3a710: LEAFEQ PASS (377 bytes, 3 relocations, map 2 lines)
    leaf equality 0122a9a0: LEAFEQ PASS (61 bytes, 5 relocations, map 1 lines)
    leaf equality 009f2550: LEAFEQ_DATA_ADDEND +0x20 ?g_subAllocators_01396880@@3PAUSAllocatorEntry_009f2450@@A 0x01396880+0 == ?AllocatorInfo@CMemoryAllocator@@1PAUCAllocatorInfo@1@A 0x01396868+24 = 0x01396880 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 009f2550: LEAFEQ PASS (77 bytes, 5 relocations, map 1 lines)
    leaf equality 009f2660: LEAFEQ_DATA_ADDEND +0x1d ?g_subAllocators_01396880@@3PAUSAllocatorEntry_009f2450@@A 0x01396880+0 == ?AllocatorInfo@CMemoryAllocator@@1PAUCAllocatorInfo@1@A 0x01396868+24 = 0x01396880 ; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R-B2-1)
    leaf equality 009f2660: LEAFEQ PASS (69 bytes, 5 relocations, map 1 lines)
    [step 7b] 02:22:45 +766s
    owner link: 20 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 02:22:47 +768s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:22:59 +780s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:22:59 +780s
    [step end] 02:22:59 +780s
    steps (s): 0=14 0b=9 0e=0 1=6 1e=1 1b=0 2=3 3=1 3d=6 3b=2 4=18 4c=1 4b=657 4w=0 4p=0 5=25 6=3 6b=12 7=0 7c=4 7d=4 7b=2 8=12 9=0 10=0 total=780
    KIT_B_LINKREPAIR_2_GATES_PASS
