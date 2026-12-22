# Landing b_B_SHADERSTATS_1 (2026-12-22): LF, kit B_SHADERSTATS_1 B_SHADERSTATS_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_SHADERSTATS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 01223cc0: OBJEQ_RENAME PASS (1 map lines, 6 sections, 8 symbols)
    [step 7d] 11:32:49 +56s
    leaf equality 0098dd10: LEAFEQ PASS (126 bytes, 8 relocations, map 2 lines)
    leaf equality 0098dd90: LEAFEQ PASS (145 bytes, 7 relocations, map 2 lines)
    leaf equality 0098de70: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 01223ce0: LEAFEQ PASS (22 bytes, 4 relocations, map 3 lines)
    leaf equality 0122a4b0: LEAFEQ PASS (10 bytes, 2 relocations, map 3 lines)
    [step 7b] 11:32:51 +58s
    owner link: 6 new owner objects + 18 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 11:32:57 +64s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:33:09 +76s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:33:09 +76s
    [step end] 11:33:09 +76s
    steps (s): 0=11 0b=2 0e=1 1=3 1e=1 1b=0 2=1 3=1 3d=5 3b=3 4=7 4b=0 4w=0 4p=0 5=9 6=4 6b=7 7=0 7c=1 7d=2 7b=6 8=12 9=0 10=0 total=76
    KIT_B_SHADERSTATS_1_GATES_PASS
