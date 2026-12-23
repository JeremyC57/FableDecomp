# Landing c_C_COUNTEDPTR_1 (2026-12-23): LF, kit C_COUNTEDPTR_1 C_COUNTEDPTR_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_COUNTEDPTR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00aebe20: LEAFEQ PASS (122 bytes, 14 relocations, map 1 lines)
    leaf equality 00af1860: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 00af4ee0: LEAFEQ PASS (299 bytes, 3 relocations, map 1 lines)
    leaf equality 00af6010: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 00b3e4a0: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 00b82a50: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 00b8ec10: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    [step 7b] 16:53:32 +208s
    owner link: 38 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 16:53:33 +209s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 16:53:45 +221s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:53:45 +221s
    [step end] 16:53:45 +221s
    steps (s): 0=12 0b=8 0e=0 1=9 1e=1 1b=0 2=2 2b=1 3=1 3d=1 3b=0 4=23 4c=1 4d=0 4b=0 4w=0 4p=0 5=53 6=11 6b=69 7=0 7c=1 7d=15 7b=1 8=12 9=0 10=0 total=221
    KIT_C_COUNTEDPTR_1_GATES_PASS
