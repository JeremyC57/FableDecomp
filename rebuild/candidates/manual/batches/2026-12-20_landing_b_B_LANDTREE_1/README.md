# Landing b_B_LANDTREE_1 (2026-12-20): LF, kit B_LANDTREE_1 B_LANDTREE_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_LANDTREE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 12:48:05 +57s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 12:48:05 +57s
    [step 7d] 12:48:06 +58s
    leaf equality 00bf6130: LEAFEQ PASS (36 bytes, 0 relocations, map 1 lines)
    leaf equality 00bf6160: LEAFEQ PASS (36 bytes, 0 relocations, map 1 lines)
    leaf equality 00bf7370: LEAFEQ PASS (43 bytes, 1 relocations, map 1 lines)
    [step 7b] 12:48:08 +60s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:48:09 +61s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:48:19 +71s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:48:19 +71s
    [step end] 12:48:19 +71s
    steps (s): 0=9 0b=3 0e=0 1=2 1e=0 1b=0 2=1 3=1 3d=5 3b=3 4=8 4b=2 4w=0 4p=0 5=5 6=0 6b=17 7=0 7c=1 7d=2 7b=1 8=10 9=0 10=0 total=71
    KIT_B_LANDTREE_1_GATES_PASS
