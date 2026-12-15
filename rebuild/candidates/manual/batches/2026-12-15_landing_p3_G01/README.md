# Landing p3_G01 (2026-12-15): PLAN3, kit G01

Prepared and gated by the agent (`pending/2026-12-15_plan3/G01/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 15:26:29 +39s
    rename equality 00865b30: OBJEQ_RENAME PASS (0 map lines, 2 sections, 1 symbols)
    rename equality 00a76490: OBJEQ_RENAME PASS (0 map lines, 4 sections, 3 symbols)
    [step 7d] 15:26:30 +40s
    leaf equality 008a8570: LEAFEQ PASS (325 bytes, 12 relocations, map 1 lines)
    [step 7b] 15:26:32 +42s
    owner link: 3 new owner objects + 1 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols gained 0
    [step 8] 15:26:34 +44s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 15:26:43 +53s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:26:43 +53s
    [step end] 15:26:43 +53s
    steps (s): 0=10 0b=3 0e=0 1=0 1e=1 1b=0 2=1 3=1 3b=0 4=11 4b=0 5=7 6=1 6b=3 7=0 7c=1 7d=2 7b=2 8=9 9=0 10=0 total=53
    KIT_G01_GATES_PASS
