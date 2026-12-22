# Landing b_B_VECMEMBERS_1 (2026-12-22): LF, kit B_VECMEMBERS_1 B_VECMEMBERS_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_VECMEMBERS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00695d90: LEAFEQ PASS (49 bytes, 1 relocations, map 1 lines)
    leaf equality 006f5260: LEAFEQ PASS (49 bytes, 1 relocations, map 1 lines)
    leaf equality 00a49f20: LEAFEQ PASS (59 bytes, 0 relocations, map 1 lines)
    leaf equality 00a73ae0: LEAFEQ PASS (57 bytes, 2 relocations, map 1 lines)
    leaf equality 00f25ce0: LEAFEQ PASS (50 bytes, 1 relocations, map 1 lines)
    leaf equality 00f26490: LEAFEQ PASS (105 bytes, 2 relocations, map 3 lines)
    leaf equality 00f28870: LEAFEQ PASS (105 bytes, 2 relocations, map 3 lines)
    [step 7b] 20:58:56 +156s
    owner link: 23 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=12; LNK2005 symbols or definers gained 0
    [step 8] 20:58:57 +157s
    moves 28 expected 28
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:59:09 +169s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:59:09 +169s
    [step end] 20:59:09 +169s
    steps (s): 0=11 0b=6 0e=0 1=4 1e=0 1b=1 2=3 3=0 3d=8 3b=9 4=18 4c=0 4b=8 4w=0 4p=0 5=24 6=2 6b=53 7=0 7c=1 7d=8 7b=1 8=12 9=0 10=0 total=169
    KIT_B_VECMEMBERS_1_GATES_PASS
