# Landing p3_P4B_R22C (2026-12-17): PLAN5, kit P4B_R22C P4B_R22C

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4B_R22C/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 21:56:07 +192s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:56:07 +192s
    [step 7d] 21:56:07 +192s
    leaf equality 0088ca20: LEAFEQ PASS (106 bytes, 1 relocations, map 2 lines)
    leaf equality 009b2ff0: LEAFEQ PASS (106 bytes, 1 relocations, map 2 lines)
    leaf equality 009b3060: LEAFEQ PASS (106 bytes, 1 relocations, map 2 lines)
    [step 7b] 21:56:08 +193s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:56:09 +194s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:56:18 +203s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:56:18 +203s
    [step end] 21:56:18 +203s
    steps (s): 0=9 0b=1 0e=1 1=2 1e=0 1b=0 2=1 3=1 3d=5 3b=4 4=4 4b=0 4w=0 4p=0 5=5 6=0 6b=159 7=0 7c=0 7d=1 7b=1 8=9 9=0 10=0 total=203
    KIT_P4B_R22C_GATES_PASS
