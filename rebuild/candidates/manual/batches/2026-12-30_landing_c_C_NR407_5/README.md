# Landing c_C_NR407_5 (2026-12-30): LF, kit C_NR407_5 C_NR407_5

Prepared and gated by the agent (`pending/2026-12-23_c/C_NR407_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b22530: LEAFEQ PASS (308 bytes, 12 relocations, map 3 lines)
    leaf equality 00b22670: LEAFEQ PASS (1217 bytes, 49 relocations, map 19 lines)
    leaf equality 00b22b40: LEAFEQ PASS (594 bytes, 17 relocations, map 2 lines)
    leaf equality 00b9d8e0: LEAFEQ PASS (160 bytes, 5 relocations, map 2 lines)
    leaf equality 00bcbc00: LEAFEQ PASS (578 bytes, 6 relocations, map 5 lines)
    leaf equality 00bcd8f0: LEAFEQ PASS (37 bytes, 1 relocations, map 2 lines)
    leaf equality 00bd8b30: LEAFEQ PASS (193 bytes, 6 relocations, map 2 lines)
    [step 7b] 01:57:41 +257s
    owner link: 37 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 01:57:42 +258s
    moves 25 expected 25
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:57:55 +271s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:57:55 +271s
    [step end] 01:57:55 +271s
    steps (s): 0=11 0b=10 0e=1 1=5 1e=1 1b=0 2=3 2b=2 3=1 3d=48 3b=13 4=30 4c=1 4d=0 4b=6 4w=0 4p=0 5=53 6=8 6b=48 7=1 7c=2 7d=12 7b=1 8=13 9=0 10=0 total=271
    KIT_C_NR407_5_GATES_PASS
