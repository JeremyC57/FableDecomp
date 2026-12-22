# Landing ne_NE3_LINK_ROWS_2 (2026-12-22): LF, kit NE3_LINK_ROWS_2 NE3_LINK_ROWS_2

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_LINK_ROWS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00413120: LEAFEQ PASS (128 bytes, 6 relocations, map 3 lines)
    leaf equality 0049e7c0: LEAFEQ PASS (248 bytes, 16 relocations, map 6 lines)
    leaf equality 0049e8c0: LEAFEQ PASS (212 bytes, 22 relocations, map 3 lines)
    leaf equality 0121a420: LEAFEQ PASS (12 bytes, 2 relocations, map 1 lines)
    leaf equality 012241b0: LEAFEQ PASS (12 bytes, 2 relocations, map 1 lines)
    leaf equality 01228c60: LEAFEQ PASS (57 bytes, 6 relocations, map 2 lines)
    leaf equality 0122a890: LEAFEQ PASS (57 bytes, 6 relocations, map 1 lines)
    [step 7b] 23:51:55 +72s
    owner link: 7 new owner objects + 23 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 23:52:02 +79s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:52:16 +93s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:52:16 +93s
    [step end] 23:52:16 +93s
    steps (s): 0=11 0b=3 0e=0 1=4 1e=1 1b=0 2=1 3=1 3d=5 3b=5 4=11 4c=1 4b=0 4w=0 4p=0 5=10 6=0 6b=14 7=0 7c=1 7d=4 7b=7 8=14 9=0 10=0 total=93
    KIT_NE3_LINK_ROWS_2_GATES_PASS
