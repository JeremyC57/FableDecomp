# Landing e4_E4_CALLS_1 (2026-12-26): LF, kit E4_CALLS_1 E4_CALLS_1

Prepared and gated by the agent (`pending/2026-12-26_e4/E4_CALLS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0074c5f0: LEAFEQ PASS (218 bytes, 16 relocations, map 3 lines)
    leaf equality 007b1f10: LEAFEQ PASS (1016 bytes, 76 relocations, map 3 lines)
    leaf equality 00818180: LEAFEQ PASS (89 bytes, 0 relocations, map 1 lines)
    leaf equality 008181e0: LEAFEQ PASS (84 bytes, 0 relocations, map 1 lines)
    leaf equality 008269a0: LEAFEQ PASS (88 bytes, 2 relocations, map 3 lines)
    leaf equality 00826a00: LEAFEQ PASS (164 bytes, 5 relocations, map 3 lines)
    leaf equality 008275b0: LEAFEQ PASS (215 bytes, 6 relocations, map 3 lines)
    [step 7b] 02:51:09 +294s
    owner link: 68 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 02:51:11 +296s
    moves 43 expected 43
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:51:23 +308s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:51:23 +308s
    [step end] 02:51:23 +308s
    steps (s): 0=11 0b=10 0e=0 1=6 1e=0 1b=1 2=4 2b=2 3=1 3d=18 3b=19 4=33 4c=0 4d=1 4b=18 4w=0 4p=0 5=94 6=6 6b=49 7=0 7c=7 7d=13 7b=2 8=12 9=0 10=0 total=308
    KIT_E4_CALLS_1_GATES_PASS
