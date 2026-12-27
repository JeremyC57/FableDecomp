# Landing c_C_OTHTAB_2 (2026-12-26): LF, kit C_OTHTAB_2 C_OTHTAB_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_OTHTAB_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a3d460: LEAFEQ PASS (129 bytes, 3 relocations, map 1 lines)
    leaf equality 00a3d570: LEAFEQ PASS (55 bytes, 2 relocations, map 1 lines)
    leaf equality 00a6d550: LEAFEQ PASS (273 bytes, 14 relocations, map 1 lines)
    leaf equality 00a9f0d0: LEAFEQ PASS (243 bytes, 9 relocations, map 1 lines)
    leaf equality 00b81e00: LEAFEQ PASS (27 bytes, 1 relocations, map 1 lines)
    leaf equality 00b84070: LEAFEQ PASS (39 bytes, 3 relocations, map 2 lines)
    leaf equality 01229630: LEAFEQ PASS (17 bytes, 2 relocations, map 2 lines)
    [step 7b] 06:45:30 +504s
    owner link: 72 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=19; LNK2005 symbols or definers gained 0
    [step 8] 06:45:32 +506s
    moves 20 expected 20
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:45:45 +519s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 3
    RESERVED marked 0
    [step 10] 06:45:45 +519s
    [step end] 06:45:45 +519s
    steps (s): 0=12 0b=25 0e=1 1=7 1e=1 1b=0 2=4 2b=3 3=1 3d=20 3b=9 4=67 4c=0 4d=1 4b=6 4w=0 4p=0 5=166 6=75 6b=72 7=0 7c=9 7d=24 7b=2 8=13 9=0 10=0 total=519
    KIT_C_OTHTAB_2_GATES_PASS
