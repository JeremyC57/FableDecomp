# Landing b_B_BANKFILLINSERT_1 (2026-12-21): LF, kit B_BANKFILLINSERT_1 B_BANKFILLINSERT_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_BANKFILLINSERT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 01:55:15 +658s
    rename equality 009d1bb0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 009d1d40: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 01:55:17 +660s
    leaf equality 009d2450: LEAFEQ PASS (52 bytes, 0 relocations, map 1 lines)
    leaf equality 009d3a20: LEAFEQ PASS (311 bytes, 7 relocations, map 6 lines)
    [step 7b] 01:55:20 +663s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:55:21 +664s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:55:35 +678s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:55:35 +678s
    [step end] 01:55:35 +678s
    steps (s): 0=12 0b=2 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=277 3b=8 4=10 4b=0 4w=1 4p=0 5=9 6=0 6b=333 7=0 7c=2 7d=3 7b=1 8=14 9=0 10=0 total=678
    KIT_B_BANKFILLINSERT_1_GATES_PASS
