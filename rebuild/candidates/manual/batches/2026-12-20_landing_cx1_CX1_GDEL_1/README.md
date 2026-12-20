# Landing cx1_CX1_GDEL_1 (2026-12-20): LF, kit CX1_GDEL_1 CX1_GDEL_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_GDEL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:53:52 +65s
    [step 7d] 03:53:53 +66s
    leaf equality 00c0eef0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c13600: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c36b70: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c48750: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 03:53:55 +68s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 03:53:56 +69s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:54:08 +81s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:54:08 +81s
    [step end] 03:54:08 +81s
    steps (s): 0=10 0b=2 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=6 3b=7 4=6 4b=0 4w=0 4p=0 5=8 6=0 6b=19 7=0 7c=1 7d=2 7b=1 8=12 9=0 10=0 total=81
    KIT_CX1_GDEL_1_GATES_PASS
