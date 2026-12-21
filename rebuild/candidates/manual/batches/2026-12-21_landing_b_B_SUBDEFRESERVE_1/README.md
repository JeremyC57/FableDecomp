# Landing b_B_SUBDEFRESERVE_1 (2026-12-21): LF, kit B_SUBDEFRESERVE_1 B_SUBDEFRESERVE_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_SUBDEFRESERVE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 04:34:04 +1294s
    rename equality 009b1620: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 009b18e0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 04:34:05 +1295s
    leaf equality 009b5310: LEAFEQ PASS (461 bytes, 11 relocations, map 3 lines)
    leaf equality 009b5f30: LEAFEQ PASS (90 bytes, 2 relocations, map 2 lines)
    leaf equality 009b79b0: LEAFEQ PASS (153 bytes, 4 relocations, map 4 lines)
    [step 7b] 04:34:08 +1298s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 04:34:08 +1298s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 04:34:20 +1310s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:34:20 +1310s
    [step end] 04:34:20 +1310s
    steps (s): 0=10 0b=4 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=333 3b=7 4=10 4b=517 4w=0 4p=0 5=12 6=0 6b=394 7=0 7c=1 7d=3 7b=0 8=12 9=0 10=0 total=1310
    KIT_B_SUBDEFRESERVE_1_GATES_PASS
