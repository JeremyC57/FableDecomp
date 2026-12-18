# Landing ap_P2_GSD_1 (2026-12-18): PLAN5, kit P2_GSD_1 P2_GSD_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/P2_GSD_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 09:14:15 +45s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 09:14:15 +45s
    [step 7d] 09:14:16 +46s
    leaf equality 0079c240: LEAFEQ PASS (70 bytes, 5 relocations, map 2 lines)
    leaf equality 007e1df0: LEAFEQ PASS (16 bytes, 1 relocations, map 2 lines)
    leaf equality 007f04b0: LEAFEQ PASS (16 bytes, 1 relocations, map 2 lines)
    [step 7b] 09:14:18 +48s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:14:18 +48s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:14:28 +58s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:14:28 +58s
    [step end] 09:14:28 +58s
    steps (s): 0=9 0b=1 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=9 3b=2 4=8 4b=0 4w=0 4p=0 5=6 6=2 6b=3 7=0 7c=1 7d=2 7b=0 8=10 9=0 10=0 total=58
    KIT_P2_GSD_1_GATES_PASS
