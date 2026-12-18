# Landing ap_AP_GD_1 (2026-12-18): PLAN5, kit AP_GD_1 AP_GD_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/AP_GD_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 008e4d60: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 009784a0: LEAFEQ PASS (82 bytes, 6 relocations, map 2 lines)
    leaf equality 00978510: LEAFEQ PASS (82 bytes, 6 relocations, map 2 lines)
    leaf equality 00978580: LEAFEQ PASS (82 bytes, 6 relocations, map 2 lines)
    leaf equality 009785f0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00978610: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00978630: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 03:06:27 +89s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:06:27 +89s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:06:36 +98s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:06:36 +98s
    [step end] 03:06:36 +98s
    steps (s): 0=9 0b=1 0e=1 1=3 1e=0 1b=0 2=1 3=1 3d=4 3b=5 4=13 4b=0 4w=0 4p=0 5=21 6=13 6b=10 7=0 7c=0 7d=6 7b=0 8=9 9=0 10=0 total=98
    KIT_AP_GD_1_GATES_PASS
