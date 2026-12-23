# Landing ne_NE3_PLAIN_ADDR_1 (2026-12-23): LF, kit NE3_PLAIN_ADDR_1 NE3_PLAIN_ADDR_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_PLAIN_ADDR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 005c2de7: LEAFEQ PASS (6 bytes, 1 relocations, map 1 lines)
    leaf equality 0088fc40: LEAFEQ_NUMBER_SYMBOL 0088fc40 +0x1: 0x013bae2c -> ?ActiveGossipCategories@CTCAIScratchpad@@2V?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@A ; step-4 grade RELOCATION_MATCH, HEAD MATCH
    leaf equality 0088fc40: LEAFEQ PASS (6 bytes, 1 relocations, map 1 lines)
    leaf equality 0088fc50: LEAFEQ_NUMBER_SYMBOL 0088fc50 +0x1: 0x013bae38 -> ?IsGossipForPlayer@CTCAIScratchpad@@2V?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@A ; step-4 grade RELOCATION_MATCH, HEAD MATCH
    leaf equality 0088fc50: LEAFEQ PASS (6 bytes, 1 relocations, map 1 lines)
    leaf equality 012240a0: LEAFEQ PASS (22 bytes, 4 relocations, map 2 lines)
    NUMBER_SYMBOL.tsv: 16 of 16 lines used
    [step 7b] 04:54:55 +82s
    owner link: 17 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:54:56 +83s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:55:07 +94s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:55:07 +94s
    [step end] 04:55:07 +94s
    steps (s): 0=10 0b=6 0e=1 1=4 1e=0 1b=0 2=2 3=0 3d=5 3b=1 4=16 4c=0 4b=2 4w=0 4p=0 5=15 6=1 6b=9 7=0 7c=0 7d=10 7b=1 8=11 9=0 10=0 total=94
    KIT_NE3_PLAIN_ADDR_1_GATES_PASS
