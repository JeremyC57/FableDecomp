# Landing e4_E4_VARS_2 (2026-12-26): LF, kit E4_VARS_2 E4_VARS_2

Prepared and gated by the agent (`pending/2026-12-26_e4/E4_VARS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 008902e0: LEAFEQ PASS (137 bytes, 8 relocations, map 2 lines)
    leaf equality 00898c40: LEAFEQ PASS (355 bytes, 12 relocations, map 2 lines)
    leaf equality 0089b5b0: LEAFEQ PASS (454 bytes, 23 relocations, map 5 lines)
    leaf equality 0095e790: LEAFEQ PASS (209 bytes, 8 relocations, map 5 lines)
    leaf equality 009bba40: LEAFEQ PASS (417 bytes, 19 relocations, map 2 lines)
    leaf equality 00cbf6dc: LEAFEQ PASS (290 bytes, 20 relocations, map 2 lines)
    leaf equality 00be0bf0: LEAFEQ PASS (180 bytes, 3 relocations, map 1 lines)
    [step 7b] 03:30:30 +228s
    owner link: 72 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=8; LNK2005 symbols or definers gained 0
    [step 8] 03:30:32 +230s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:30:47 +245s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:30:47 +245s
    [step end] 03:30:47 +245s
    steps (s): 0=11 0b=14 0e=1 1=5 1e=1 1b=0 2=3 2b=2 3=1 3d=5 3b=4 4=31 4c=1 4d=0 4b=4 4w=0 4p=0 5=104 6=10 6b=13 7=0 7c=9 7d=9 7b=2 8=15 9=0 10=0 total=245
    KIT_E4_VARS_2_GATES_PASS
