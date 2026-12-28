# Landing c_C_WEATHER_1 (2026-12-28): LF, kit C_WEATHER_1 C_WEATHER_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_WEATHER_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b439c0: LEAFEQ PASS (356 bytes, 4 relocations, map 1 lines)
    leaf equality 00b51f60: LEAFEQ PASS (292 bytes, 2 relocations, map 1 lines)
    leaf equality 00b52090: LEAFEQ PASS (142 bytes, 1 relocations, map 1 lines)
    leaf equality 00b52160: LEAFEQ PASS (235 bytes, 12 relocations, map 1 lines)
    leaf equality 00b52dd0: LEAFEQ PASS (4489 bytes, 23 relocations, map 1 lines)
    leaf equality 00b54890: LEAFEQ PASS (1431 bytes, 50 relocations, map 1 lines)
    leaf equality 00b54e30: LEAFEQ PASS (1901 bytes, 53 relocations, map 1 lines)
    [step 7b] 21:02:25 +254s
    owner link: 29 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=16; LNK2005 symbols or definers gained 0
    [step 8] 21:02:26 +255s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:02:40 +269s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:02:40 +269s
    [step end] 21:02:40 +269s
    steps (s): 0=15 0b=20 0e=1 1=4 1e=1 1b=0 2=2 2b=3 3=1 3d=0 3b=1 4=53 4c=1 4d=0 4b=16 4w=0 4p=0 5=58 6=0 6b=56 7=0 7c=7 7d=14 7b=1 8=14 9=0 10=0 total=269
    KIT_C_WEATHER_1_GATES_PASS
