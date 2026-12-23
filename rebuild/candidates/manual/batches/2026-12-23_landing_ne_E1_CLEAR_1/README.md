# Landing ne_E1_CLEAR_1 (2026-12-23): LF, kit E1_CLEAR_1 E1_CLEAR_1

Prepared and gated by the agent (`pending/2026-12-22_ne/E1_CLEAR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 007ae3d0: LEAFEQ PASS (1104 bytes, 77 relocations, map 3 lines)
    leaf equality 0082f310: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 008832c0: LEAFEQ PASS (51 bytes, 1 relocations, map 1 lines)
    leaf equality 00883c20: LEAFEQ PASS (51 bytes, 1 relocations, map 1 lines)
    leaf equality 00a61210: LEAFEQ PASS (51 bytes, 1 relocations, map 1 lines)
    leaf equality 00a61400: LEAFEQ PASS (51 bytes, 1 relocations, map 1 lines)
    [step 7b] 20:11:49 +469s
    owner link: 57 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=15; LNK2005 symbols or definers gained 0
    [step 8] 20:11:51 +471s
    moves 21 expected 21
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 3
    [step 9] 20:12:05 +485s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:12:05 +485s
    [step end] 20:12:05 +485s
    steps (s): 0=12 0b=24 0e=2 1=7 1e=0 1b=1 2=5 2b=2 3=1 3d=11 3b=25 4=34 4c=1 4d=0 4b=0 4w=0 4p=0 5=93 6=4 6b=221 7=0 7c=4 7d=21 7b=2 8=14 9=0 10=0 total=485
    KIT_E1_CLEAR_1_GATES_PASS
