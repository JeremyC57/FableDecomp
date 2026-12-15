# Landing p3_N1_IDB (2026-12-15): PLAN3, kit N1_IDB

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_IDB/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:00:57 +31s
    [step 7d] 21:00:58 +32s
    leaf equality 006b81a0: LEAFEQ PASS (54 bytes, 4 relocations, map 2 lines)
    leaf equality 008f6de0: LEAFEQ PASS (61 bytes, 4 relocations, map 2 lines)
    leaf equality 00a5ed00: LEAFEQ PASS (63 bytes, 4 relocations, map 2 lines)
    leaf equality 00a6a440: LEAFEQ PASS (136 bytes, 4 relocations, map 2 lines)
    [step 7b] 21:00:59 +33s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:01:00 +34s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:01:08 +42s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:01:08 +42s
    [step end] 21:01:08 +42s
    steps (s): 0=6 0b=1 0e=1 1=0 1e=0 1b=1 2=1 3=0 3b=2 4=6 4b=0 5=7 6=3 6b=2 7=0 7c=1 7d=1 7b=1 8=8 9=0 10=0 total=42
    KIT_N1_IDB_GATES_PASS
