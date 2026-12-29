# Landing a_A_HEAP_1 (2026-12-29): LF, kit A_HEAP_1 A_HEAP_1

Prepared and gated by the agent (`pending/2026-12-29_a/A_HEAP_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b495f0: LEAFEQ PASS (22 bytes, 3 relocations, map 1 lines)
    leaf equality 00b49610: LEAFEQ PASS (46 bytes, 1 relocations, map 1 lines)
    leaf equality 00b49640: LEAFEQ PASS (22 bytes, 3 relocations, map 1 lines)
    leaf equality 00b49660: LEAFEQ PASS (46 bytes, 1 relocations, map 2 lines)
    leaf equality 00b496b0: LEAFEQ PASS (43 bytes, 4 relocations, map 1 lines)
    leaf equality 00b496e0: LEAFEQ PASS (43 bytes, 4 relocations, map 1 lines)
    leaf equality 00b49710: LEAFEQ PASS (43 bytes, 4 relocations, map 1 lines)
    [step 7b] 09:13:16 +134s
    owner link: 19 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:13:17 +135s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:13:29 +147s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 2
    RESERVED marked 0
    [step 10] 09:13:29 +147s
    [step end] 09:13:29 +147s
    steps (s): 0=19 0b=9 0e=1 1=5 1e=1 1b=0 2=1 2b=2 3=1 3d=7 3b=1 4=17 4c=1 4d=0 4b=6 4w=0 4p=0 5=30 6=18 6b=9 7=0 7c=0 7d=6 7b=1 8=12 9=0 10=0 total=147
    KIT_A_HEAP_1_GATES_PASS
