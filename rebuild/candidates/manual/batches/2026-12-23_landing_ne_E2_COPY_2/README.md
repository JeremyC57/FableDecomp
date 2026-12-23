# Landing ne_E2_COPY_2 (2026-12-23): LF, kit E2_COPY_2 E2_COPY_2

Prepared and gated by the agent (`pending/2026-12-22_ne/E2_COPY_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0084dc10: LEAFEQ PASS (966 bytes, 25 relocations, map 1 lines)
    leaf equality 008af6e0: LEAFEQ PASS (150 bytes, 6 relocations, map 3 lines)
    leaf equality 009130d0: LEAFEQ PASS (954 bytes, 28 relocations, map 4 lines)
    leaf equality 00951430: LEAFEQ PASS (1765 bytes, 64 relocations, map 1 lines)
    leaf equality 00952890: LEAFEQ PASS (1509 bytes, 87 relocations, map 1 lines)
    leaf equality 00969ae0: LEAFEQ PASS (460 bytes, 23 relocations, map 5 lines)
    leaf equality 0097dcb0: LEAFEQ PASS (674 bytes, 31 relocations, map 1 lines)
    [step 7b] 17:02:10 +215s
    owner link: 25 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 17:02:12 +217s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:02:27 +232s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:02:27 +232s
    [step end] 17:02:27 +232s
    steps (s): 0=11 0b=14 0e=1 1=8 1e=1 1b=0 2=2 2b=2 3=1 3d=1 3b=0 4=24 4c=1 4d=0 4b=0 4w=0 4p=0 5=51 6=30 6b=50 7=0 7c=1 7d=16 7b=2 8=15 9=0 10=0 total=232
    KIT_E2_COPY_2_GATES_PASS
