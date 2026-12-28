# Landing c_C_SHARED_1 (2026-12-28): LF, kit C_SHARED_1 C_SHARED_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_SHARED_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009ac3c0: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 009d31b0: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 00a98600: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    leaf equality 00b840a0: LEAFEQ PASS (32 bytes, 1 relocations, map 2 lines)
    leaf equality 00c1d4e0: LEAFEQ PASS (32 bytes, 3 relocations, map 2 lines)
    leaf equality 00f34c50: LEAFEQ PASS (105 bytes, 2 relocations, map 3 lines)
    leaf equality 00f35450: LEAFEQ PASS (105 bytes, 2 relocations, map 3 lines)
    [step 7b] 01:15:25 +345s
    owner link: 38 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=16; LNK2005 symbols or definers gained 0
    [step 8] 01:15:26 +346s
    moves 47 expected 47
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:15:38 +358s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:15:38 +358s
    [step end] 01:15:38 +358s
    steps (s): 0=17 0b=8 0e=1 1=7 1e=1 1b=0 2=4 2b=2 3=1 3d=61 3b=20 4=21 4c=1 4d=0 4b=43 4w=0 4p=0 5=49 6=4 6b=91 7=0 7c=2 7d=11 7b=1 8=12 9=0 10=0 total=358
    KIT_C_SHARED_1_GATES_PASS
