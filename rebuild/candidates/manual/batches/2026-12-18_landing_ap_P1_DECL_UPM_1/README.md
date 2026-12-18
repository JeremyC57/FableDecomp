# Landing ap_P1_DECL_UPM_1 (2026-12-18): PLAN6, kit P1_DECL_UPM_1 P1_DECL_UPM_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/P1_DECL_UPM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 08:22:29 +33s
    [step 7d] 08:22:30 +34s
    leaf equality 004084b0: LEAFEQ PASS (67 bytes, 4 relocations, map 1 lines)
    leaf equality 00408500: LEAFEQ PASS (67 bytes, 4 relocations, map 1 lines)
    leaf equality 00408550: LEAFEQ PASS (67 bytes, 4 relocations, map 1 lines)
    leaf equality 004085a0: LEAFEQ PASS (67 bytes, 4 relocations, map 1 lines)
    [step 7b] 08:22:32 +36s
    owner link: 4 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=4; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=16; LNK2005 symbols or definers gained 0
    [step 8] 08:22:32 +36s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:22:42 +46s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:22:42 +46s
    [step end] 08:22:42 +46s
    steps (s): 0=10 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=0 3d=1 3b=0 4=7 4b=0 4w=0 4p=0 5=8 6=0 6b=2 7=0 7c=1 7d=2 7b=0 8=10 9=0 10=0 total=46
    KIT_P1_DECL_UPM_1_GATES_PASS
