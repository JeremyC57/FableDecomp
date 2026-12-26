# Landing e4_E4_VARS_1 (2026-12-26): LF, kit E4_VARS_1 E4_VARS_1

Prepared and gated by the agent (`pending/2026-12-26_e4/E4_VARS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a65330: LEAFEQ PASS (96 bytes, 6 relocations, map 3 lines)
    leaf equality 00a65410: LEAFEQ PASS (110 bytes, 3 relocations, map 3 lines)
    leaf equality 00a65590: LEAFEQ PASS (248 bytes, 12 relocations, map 3 lines)
    leaf equality 00a65830: LEAFEQ PASS (108 bytes, 5 relocations, map 3 lines)
    leaf equality 00b23b90: LEAFEQ PASS (19 bytes, 1 relocations, map 2 lines)
    leaf equality 00b52b30: LEAFEQ PASS (665 bytes, 14 relocations, map 2 lines)
    leaf equality 00b990b0: LEAFEQ PASS (276 bytes, 1 relocations, map 2 lines)
    [step 7b] 01:18:30 +218s
    owner link: 46 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:18:31 +219s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:18:43 +231s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:18:43 +231s
    [step end] 01:18:43 +231s
    steps (s): 0=48 0b=11 0e=0 1=7 1e=0 1b=1 2=3 2b=2 3=2 3d=6 3b=7 4=25 4c=1 4d=0 4b=28 4w=0 4p=0 5=52 6=1 6b=9 7=0 7c=1 7d=14 7b=1 8=12 9=0 10=0 total=231
    KIT_E4_VARS_1_GATES_PASS
