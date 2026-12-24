# Landing c_C_ACTTAB_2 (2026-12-24): LF, kit C_ACTTAB_2 C_ACTTAB_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_ACTTAB_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 008cedd0: LEAFEQ PASS (54 bytes, 4 relocations, map 2 lines)
    leaf equality 008d60f0: LEAFEQ PASS (43 bytes, 3 relocations, map 1 lines)
    leaf equality 008e4c80: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 008e4ca0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 008f56e0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00916610: LEAFEQ PASS (43 bytes, 3 relocations, map 1 lines)
    leaf equality 009538b0: LEAFEQ PASS (43 bytes, 3 relocations, map 1 lines)
    [step 7b] 18:36:16 +172s
    owner link: 28 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 18:36:18 +174s
    moves 23 expected 23
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:36:33 +189s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:36:34 +190s
    [step end] 18:36:34 +190s
    steps (s): 0=13 0b=5 0e=1 1=4 1e=0 1b=1 2=1 2b=3 3=1 3d=7 3b=9 4=20 4c=1 4d=0 4b=0 4w=0 4p=0 5=32 6=30 6b=31 7=0 7c=1 7d=10 7b=2 8=15 9=1 10=0 total=190
    KIT_C_ACTTAB_2_GATES_PASS
