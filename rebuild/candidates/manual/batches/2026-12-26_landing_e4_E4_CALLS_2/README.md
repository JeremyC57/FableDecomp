# Landing e4_E4_CALLS_2 (2026-12-26): LF, kit E4_CALLS_2 E4_CALLS_2

Prepared and gated by the agent (`pending/2026-12-26_e4/E4_CALLS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01229270: LEAFEQ PASS (10 bytes, 2 relocations, map 3 lines)
    leaf equality 0122a4d0: LEAFEQ PASS (10 bytes, 2 relocations, map 3 lines)
    leaf equality 0122a6a0: LEAFEQ PASS (10 bytes, 2 relocations, map 3 lines)
    leaf equality 0122a780: LEAFEQ PASS (10 bytes, 2 relocations, map 3 lines)
    leaf equality 0122ae00: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 0122ae10: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 0122ae20: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    [step 7b] 05:12:48 +250s
    owner link: 57 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 05:12:49 +251s
    moves 26 expected 26
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:13:01 +263s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:13:01 +263s
    [step end] 05:13:01 +263s
    steps (s): 0=11 0b=15 0e=1 1=4 1e=1 1b=0 2=3 2b=2 3=1 3d=12 3b=13 4=39 4c=0 4d=1 4b=9 4w=1 4p=0 5=73 6=6 6b=38 7=0 7c=10 7d=9 7b=1 8=12 9=0 10=0 total=263
    KIT_E4_CALLS_2_GATES_PASS
