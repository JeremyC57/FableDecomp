# Landing p3_N4_FIX1 (2026-12-16): PLAN3, kit N4_FIX1 N4_FIX1

Prepared and gated by the agent (`pending/2026-12-15_plan3/N4_FIX1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 08:10:02 +211s
    rename equality 00ac56f0: OBJEQ_RENAME PASS (1 map lines, 5 sections, 19 symbols)
    rename equality 006e11f0: OBJEQ_RENAME PASS (2 map lines, 31 sections, 57 symbols)
    [step 7d] 08:10:04 +213s
    leaf equality 006c1dd0: LEAFEQ PASS (158 bytes, 4 relocations, map 3 lines)
    [step 7b] 08:10:05 +214s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 08:10:06 +215s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 08:10:15 +224s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:10:15 +224s
    [step end] 08:10:15 +224s
    steps (s): 0=10 0b=1 0e=1 1=0 1e=1 1b=0 2=1 3=1 3d=156 3b=1 4=9 4b=0 5=8 6=3 6b=19 7=0 7c=2 7d=1 7b=1 8=9 9=0 10=0 total=224
    KIT_N4_FIX1_GATES_PASS
