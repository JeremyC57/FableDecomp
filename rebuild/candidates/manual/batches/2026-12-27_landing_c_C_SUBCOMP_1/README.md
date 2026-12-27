# Landing c_C_SUBCOMP_1 (2026-12-27): LF, kit C_SUBCOMP_1 C_SUBCOMP_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_SUBCOMP_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00f334c0: LEAFEQ PASS (30 bytes, 1 relocations, map 2 lines)
    leaf equality 00f334e0: LEAFEQ PASS (380 bytes, 13 relocations, map 2 lines)
    leaf equality 00f33b90: LEAFEQ PASS (364 bytes, 11 relocations, map 1 lines)
    leaf equality 00f34330: LEAFEQ PASS (400 bytes, 14 relocations, map 6 lines)
    leaf equality 00f344f0: LEAFEQ PASS (26 bytes, 0 relocations, map 1 lines)
    leaf equality 00f349f0: LEAFEQ PASS (364 bytes, 11 relocations, map 1 lines)
    leaf equality 00f351f0: LEAFEQ PASS (364 bytes, 11 relocations, map 1 lines)
    [step 7b] 19:05:02 +160s
    owner link: 17 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:05:03 +161s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:05:18 +176s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:05:18 +176s
    [step end] 19:05:18 +176s
    steps (s): 0=11 0b=3 0e=1 1=3 1e=0 1b=1 2=1 2b=2 3=1 3d=7 3b=3 4=22 4c=1 4d=0 4b=0 4w=0 4p=0 5=27 6=16 6b=51 7=0 7c=1 7d=8 7b=1 8=15 9=0 10=0 total=176
    KIT_C_SUBCOMP_1_GATES_PASS
