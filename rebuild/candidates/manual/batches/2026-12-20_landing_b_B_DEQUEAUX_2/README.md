# Landing b_B_DEQUEAUX_2 (2026-12-20): LF, kit B_DEQUEAUX_2 B_DEQUEAUX_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_DEQUEAUX_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 22:07:23 +104s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 22:07:23 +104s
    [step 7d] 22:07:24 +105s
    leaf equality 00912840: LEAFEQ PASS (860 bytes, 19 relocations, map 2 lines)
    leaf equality 00912ba0: LEAFEQ PASS (1314 bytes, 24 relocations, map 2 lines)
    leaf equality 00913d60: LEAFEQ PASS (262 bytes, 2 relocations, map 2 lines)
    [step 7b] 22:07:27 +108s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 22:07:28 +109s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:07:40 +121s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:07:40 +121s
    [step end] 22:07:40 +121s
    steps (s): 0=11 0b=4 0e=1 1=3 1e=1 1b=0 2=1 3=1 3d=22 3b=1 4=11 4b=0 4w=0 4p=0 5=7 6=0 6b=40 7=0 7c=1 7d=3 7b=1 8=12 9=0 10=0 total=121
    KIT_B_DEQUEAUX_2_GATES_PASS
