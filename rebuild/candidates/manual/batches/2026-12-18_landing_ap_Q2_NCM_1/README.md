# Landing ap_Q2_NCM_1 (2026-12-18): PLAN7, kit Q2_NCM_1 Q2_NCM_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/Q2_NCM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 008df680: OBJEQ_RENAME PASS (1 map lines, 17 sections, 29 symbols)
    rename equality 008f39a0: OBJEQ_RENAME PASS (4 map lines, 21 sections, 35 symbols)
    [step 7d] 20:16:18 +258s
    leaf equality 00740640: LEAFEQ PASS (226 bytes, 16 relocations, map 3 lines)
    leaf equality 008cb1a0: LEAFEQ PASS (175 bytes, 10 relocations, map 5 lines)
    leaf equality 008cc180: LEAFEQ PASS (177 bytes, 17 relocations, map 3 lines)
    leaf equality 0094b530: LEAFEQ PASS (116 bytes, 10 relocations, map 2 lines)
    [step 7b] 20:16:20 +260s
    owner link: 15 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 20:16:20 +260s
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:16:30 +270s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:16:30 +270s
    [step end] 20:16:30 +270s
    steps (s): 0=11 0b=4 0e=0 1=2 1e=1 1b=0 2=1 3=0 3d=83 3b=9 4=15 4b=0 4w=0 4p=0 5=25 6=10 6b=93 7=0 7c=4 7d=2 7b=0 8=10 9=0 10=0 total=270
    KIT_Q2_NCM_1_GATES_PASS
