# Landing b_B_LINK_ROWBUGS_1 (2026-12-22): LF, kit B_LINK_ROWBUGS_1 B_LINK_ROWBUGS_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_LINK_ROWBUGS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0055d180: OBJEQ_RENAME PASS (1 map lines, 19 sections, 63 symbols)
    rename equality 00c0ce50: OBJEQ_RENAME PASS (1 map lines, 5 sections, 13 symbols)
    [step 7d] 14:31:33 +67s
    leaf equality 00ab3810: LEAFEQ PASS (83 bytes, 1 relocations, map 1 lines)
    leaf equality 00c48f80: LEAFEQ PASS (139 bytes, 9 relocations, map 2 lines)
    leaf equality 00c4d340: LEAFEQ PASS (245 bytes, 12 relocations, map 3 lines)
    leaf equality 00c591f0: LEAFEQ PASS (77 bytes, 1 relocations, map 1 lines)
    [step 7b] 14:31:34 +68s
    owner link: 7 new owner objects + 1 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 14:31:36 +70s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 14:31:47 +81s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:31:47 +81s
    [step end] 14:31:47 +81s
    steps (s): 0=11 0b=2 0e=1 1=6 1e=0 1b=0 2=2 3=0 3d=5 3b=2 4=11 4b=0 4w=0 4p=0 5=9 6=4 6b=12 7=0 7c=2 7d=1 7b=2 8=11 9=0 10=0 total=81
    KIT_B_LINK_ROWBUGS_1_GATES_PASS
