# Landing lf_LF22_PUSHHEAP_1 (2026-12-22): LF, kit LF22_PUSHHEAP_1 LF22_PUSHHEAP_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF22_PUSHHEAP_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 00:49:48 +716s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 00:49:48 +716s
    [step 7d] 00:49:49 +717s
    leaf equality 006b9000: LEAFEQ PASS (246 bytes, 3 relocations, map 1 lines)
    leaf equality 00a801a0: LEAFEQ PASS (246 bytes, 3 relocations, map 1 lines)
    leaf equality 00ae9b00: LEAFEQ PASS (246 bytes, 3 relocations, map 1 lines)
    [step 7b] 00:49:55 +723s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:49:57 +725s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:50:20 +748s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:50:20 +748s
    [step end] 00:50:20 +748s
    steps (s): 0=21 0b=4 0e=1 1=9 1e=1 1b=1 2=1 3=1 3d=8 3b=3 4=11 4b=0 4w=0 4p=0 5=16 6=1 6b=637 7=0 7c=1 7d=6 7b=2 8=23 9=0 10=0 total=748
    KIT_LF22_PUSHHEAP_1_GATES_PASS
