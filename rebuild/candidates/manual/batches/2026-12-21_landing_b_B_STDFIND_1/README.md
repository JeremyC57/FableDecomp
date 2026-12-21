# Landing b_B_STDFIND_1 (2026-12-21): LF, kit B_STDFIND_1 B_STDFIND_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_STDFIND_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 00:50:34 +258s
    rename equality 0091f680: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00a7d0e0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 00:50:36 +260s
    leaf equality 0091ffe0: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    leaf equality 00b389d0: LEAFEQ PASS (216 bytes, 4 relocations, map 1 lines)
    [step 7b] 00:50:37 +261s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:50:38 +262s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:50:50 +274s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:50:50 +274s
    [step end] 00:50:50 +274s
    steps (s): 0=11 0b=2 0e=1 1=2 1e=0 1b=1 2=1 3=0 3d=4 3b=2 4=6 4b=0 4w=0 4p=0 5=8 6=0 6b=219 7=0 7c=2 7d=1 7b=1 8=12 9=0 10=0 total=274
    KIT_B_STDFIND_1_GATES_PASS
