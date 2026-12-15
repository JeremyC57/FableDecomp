# Landing p3_N1_INV1 (2026-12-15): PLAN3, kit N1_INV1

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_INV1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 20:38:07 +111s
    leaf equality 0041c965: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 0041c972: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 0041c994: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 0041ca31: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 0041ca3e: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    leaf equality 0041ca52: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    [step 7b] 20:38:10 +114s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 20:38:10 +114s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:38:19 +123s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:38:19 +123s
    [step end] 20:38:19 +123s
    steps (s): 0=7 0b=3 0e=0 1=0 1e=1 1b=0 2=2 3=0 3b=5 4=12 4b=6 5=11 6=0 6b=62 7=0 7c=1 7d=3 7b=0 8=9 9=0 10=0 total=123
    KIT_N1_INV1_GATES_PASS
