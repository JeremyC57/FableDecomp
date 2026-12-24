# Landing c_C_RES_2 (2026-12-24): LF, kit C_RES_2 C_RES_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_RES_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a2b690: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00abef60: LEAFEQ PASS (52 bytes, 5 relocations, map 1 lines)
    leaf equality 00abf0c0: LEAFEQ PASS (63 bytes, 6 relocations, map 1 lines)
    leaf equality 00bfb210: LEAFEQ PASS (885 bytes, 11 relocations, map 4 lines)
    leaf equality 00bfbc80: LEAFEQ PASS (145 bytes, 4 relocations, map 2 lines)
    leaf equality 009cb330: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00bdd640: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 19:49:36 +235s
    owner link: 19 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 19:49:39 +237s
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:49:55 +254s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:49:55 +254s
    [step end] 19:49:55 +254s
    steps (s): 0=15 0b=10 0e=2 1=6 1e=1 1b=0 2=2 2b=2 3=1 3d=33 3b=11 4=19 4c=0 4d=1 4b=41 4w=1 4p=0 5=38 6=12 6b=28 7=0 7c=4 7d=6 7b=2 8=17 9=0 10=0 total=254
    KIT_C_RES_2_GATES_PASS
