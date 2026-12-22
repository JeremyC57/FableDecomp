# Landing ne_NE3_EVENT_SET_1 (2026-12-22): LF, kit NE3_EVENT_SET_1 NE3_EVENT_SET_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_EVENT_SET_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01212f60: LEAFEQ PASS (483 bytes, 41 relocations, map 10 lines)
    leaf equality 01212f6b: LEAFEQ PASS (483 bytes, 41 relocations, map 10 lines)
    leaf equality 01212f73: LEAFEQ PASS (483 bytes, 41 relocations, map 10 lines)
    leaf equality 012133f6: LEAFEQ PASS (298 bytes, 26 relocations, map 6 lines)
    leaf equality 012133fe: LEAFEQ PASS (298 bytes, 26 relocations, map 6 lines)
    leaf equality 01213406: LEAFEQ PASS (298 bytes, 26 relocations, map 6 lines)
    leaf equality 0121343b: LEAFEQ PASS (143 bytes, 11 relocations, map 5 lines)
    [step 7b] 22:45:55 +557s
    owner link: 142 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=88; LNK2005 symbols or definers gained 0
    [step 8] 22:45:57 +559s
    moves 53 expected 53
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:46:09 +571s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:46:09 +571s
    [step end] 22:46:09 +571s
    steps (s): 0=14 0b=33 0e=0 1=21 1e=1 1b=0 2=4 3=1 3d=5 3b=16 4=86 4c=1 4b=13 4w=0 4p=0 5=130 6=168 6b=14 7=0 7c=13 7d=36 7b=2 8=12 9=0 10=0 total=571
    KIT_NE3_EVENT_SET_1_GATES_PASS
