# Landing p3_G04 (2026-12-15): PLAN3, kit G04

Prepared and gated by the agent (`pending/2026-12-15_plan3/G04/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 16:22:03 +54s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 16:22:03 +54s
    [step 7d] 16:22:04 +55s
    leaf equality 008a7d60: LEAFEQ PASS (151 bytes, 8 relocations, map 3 lines)
    leaf equality 008a7e00: LEAFEQ PASS (190 bytes, 9 relocations, map 5 lines)
    [step 7b] 16:22:06 +57s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 16:22:07 +58s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 16:22:17 +68s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:22:17 +68s
    [step end] 16:22:17 +68s
    steps (s): 0=8 0b=1 0e=0 1=0 1e=1 1b=0 2=1 3=1 3b=3 4=7 4b=0 5=5 6=2 6b=25 7=0 7c=1 7d=2 7b=1 8=10 9=0 10=0 total=68
    KIT_G04_GATES_PASS
