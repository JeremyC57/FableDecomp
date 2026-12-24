# Landing ne_E1_CALLS_1 (2026-12-24): LF, kit E1_CALLS_1 E1_CALLS_1

Prepared and gated by the agent (`pending/2026-12-22_ne/E1_CALLS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004f932c: LEAFEQ PASS (220 bytes, 6 relocations, map 2 lines)
    leaf equality 0051adc0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 0052c630: LEAFEQ PASS (105 bytes, 3 relocations, map 2 lines)
    leaf equality 0057598a: LEAFEQ PASS (53 bytes, 2 relocations, map 2 lines)
    leaf equality 00594637: LEAFEQ PASS (82 bytes, 4 relocations, map 2 lines)
    leaf equality 00594e4d: LEAFEQ PASS (135 bytes, 5 relocations, map 4 lines)
    leaf equality 005bc836: LEAFEQ PASS (91 bytes, 1 relocations, map 2 lines)
    [step 7b] 01:35:35 +464s
    owner link: 69 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:35:36 +465s
    moves 58 expected 58
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:35:49 +478s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:35:50 +479s
    [step end] 01:35:50 +479s
    steps (s): 0=14 0b=32 0e=1 1=23 1e=1 1b=0 2=3 2b=2 3=1 3d=84 3b=34 4=33 4c=1 4d=0 4b=74 4w=0 4p=0 5=96 6=5 6b=17 7=0 7c=26 7d=16 7b=1 8=13 9=1 10=0 total=479
    KIT_E1_CALLS_1_GATES_PASS
