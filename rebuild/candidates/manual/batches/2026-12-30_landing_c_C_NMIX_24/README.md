# Landing c_C_NMIX_24 (2026-12-30): LF, kit C_NMIX_24 C_NMIX_24

Prepared and gated by the agent (`pending/2026-12-23_c/C_NMIX_24/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00f3ea50: LEAFEQ PASS (2379 bytes, 49 relocations, map 1 lines)
    leaf equality 00f3f3a0: LEAFEQ PASS (507 bytes, 8 relocations, map 1 lines)
    leaf equality 00f3f5a0: LEAFEQ PASS (245 bytes, 5 relocations, map 1 lines)
    leaf equality 00f3f820: LEAFEQ PASS (57 bytes, 2 relocations, map 1 lines)
    leaf equality 00f3f890: LEAFEQ PASS (203 bytes, 6 relocations, map 1 lines)
    leaf equality 00a86110: LEAFEQ PASS (1967 bytes, 21 relocations, map 1 lines)
    leaf equality 00a86cd0: LEAFEQ PASS (331 bytes, 10 relocations, map 1 lines)
    [step 7b] 18:04:23 +633s
    owner link: 80 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=161; LNK2005 symbols or definers gained 0
    [step 8] 18:04:24 +634s
    moves 45 expected 45
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:04:37 +647s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 18:04:37 +647s
    [step end] 18:04:37 +647s
    steps (s): 0=19 0b=20 0e=3 1=15 1e=1 1b=1 2=2 2b=3 3=1 3d=103 3b=3 4=71 4c=1 4d=0 4b=52 4w=0 4p=0 5=204 6=10 6b=88 7=0 7c=3 7d=32 7b=1 8=13 9=0 10=0 total=647
    KIT_C_NMIX_24_GATES_PASS
