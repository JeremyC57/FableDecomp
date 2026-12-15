# Landing p3_S2_SIZE2 (2026-12-15): PLAN3, kit S2_SIZE2

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_SIZE2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00774730: LEAFEQ PASS (419 bytes, 16 relocations, map 4 lines)
    leaf equality 00774d20: LEAFEQ PASS (1149 bytes, 44 relocations, map 7 lines)
    leaf equality 00785620: LEAFEQ PASS (1301 bytes, 49 relocations, map 5 lines)
    leaf equality 007c1000: LEAFEQ PASS (4510 bytes, 159 relocations, map 8 lines)
    leaf equality 00868ce0: LEAFEQ PASS (360 bytes, 14 relocations, map 4 lines)
    leaf equality 0094c050: LEAFEQ PASS (1859 bytes, 91 relocations, map 4 lines)
    [step 7b] 18:36:36 +284s
    owner link: 29 new owner objects + 39 definers: rc=145 LNK2005/LNK1169 lines=42; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=42; LNK2005 symbols or definers gained 0
    [step 8] 18:37:01 +309s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 18:37:10 +318s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:37:10 +318s
    [step end] 18:37:10 +318s
    steps (s): 0=7 0b=25 0e=1 1=0 1e=1 1b=0 2=2 3=0 3b=1 4=63 4b=63 5=58 6=7 6b=31 7=0 7c=0 7d=24 7b=25 8=9 9=0 10=0 total=318
    KIT_S2_SIZE2_GATES_PASS
