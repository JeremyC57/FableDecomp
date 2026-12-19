# Landing cx1_CX1_FWD_1 (2026-12-19): LF, kit CX1_FWD_1 CX1_FWD_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_FWD_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0089b110: OBJEQ_RENAME PASS (1 map lines, 5 sections, 16 symbols)
    rename equality 008a8440: OBJEQ_RENAME PASS (1 map lines, 7 sections, 17 symbols)
    [step 7d] 09:05:02 +461s
    leaf equality 00434ba0: LEAFEQ PASS (83 bytes, 0 relocations, map 1 lines)
    leaf equality 00437910: LEAFEQ PASS (11 bytes, 1 relocations, map 2 lines)
    leaf equality 006a4dc0: LEAFEQ PASS (8 bytes, 1 relocations, map 2 lines)
    leaf equality 006e7280: LEAFEQ PASS (8 bytes, 1 relocations, map 2 lines)
    [step 7b] 09:05:04 +463s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 09:05:05 +464s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:05:14 +473s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:05:14 +473s
    [step end] 09:05:14 +473s
    steps (s): 0=10 0b=5 0e=0 1=2 1e=0 1b=1 2=1 3=0 3d=38 3b=10 4=10 4b=89 4w=0 4p=0 5=13 6=0 6b=279 7=0 7c=3 7d=2 7b=1 8=9 9=0 10=0 total=473
    KIT_CX1_FWD_1_GATES_PASS
