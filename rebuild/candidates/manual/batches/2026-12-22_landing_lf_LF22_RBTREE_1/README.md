# Landing lf_LF22_RBTREE_1 (2026-12-22): LF, kit LF22_RBTREE_1 LF22_RBTREE_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF22_RBTREE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 00:34:45 +822s
    rename equality 006da040: OBJEQ_RENAME PASS (1 map lines, 3 sections, 2 symbols)
    rename equality 006da0b0: OBJEQ_RENAME PASS (1 map lines, 3 sections, 2 symbols)
    [step 7d] 00:34:48 +825s
    leaf equality 005bac05: LEAFEQ PASS (41 bytes, 1 relocations, map 2 lines)
    leaf equality 005bb090: LEAFEQ PASS (23 bytes, 2 relocations, map 2 lines)
    [step 7b] 00:34:51 +828s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:34:53 +830s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:35:16 +853s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:35:16 +853s
    [step end] 00:35:16 +853s
    steps (s): 0=16 0b=4 0e=1 1=7 1e=1 1b=0 2=4 3=1 3d=7 3b=6 4=15 4b=0 4w=0 4p=0 5=15 6=1 6b=742 7=0 7c=3 7d=3 7b=2 8=23 9=0 10=0 total=853
    KIT_LF22_RBTREE_1_GATES_PASS
