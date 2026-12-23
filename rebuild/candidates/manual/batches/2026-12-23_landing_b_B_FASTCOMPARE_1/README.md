# Landing b_B_FASTCOMPARE_1 (2026-12-23): LF, kit B_FASTCOMPARE_1 B_FASTCOMPARE_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_FASTCOMPARE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00cbc3c0: OBJEQ_RENAME PASS (1 map lines, 13 sections, 19 symbols)
    rename equality 00cbd0f0: OBJEQ_RENAME PASS (1 map lines, 8 sections, 14 symbols)
    rename equality 00cbdad0: OBJEQ_RENAME PASS (1 map lines, 9 sections, 14 symbols)
    [step 7d] 02:26:04 +128s
    leaf equality 006fa4e0: LEAFEQ PASS (1444 bytes, 111 relocations, map 1 lines)
    leaf equality 009e5120: LEAFEQ PASS (68 bytes, 2 relocations, map 3 lines)
    leaf equality 009e51c0: LEAFEQ PASS (61 bytes, 2 relocations, map 3 lines)
    [step 7b] 02:26:07 +131s
    owner link: 37 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 02:26:08 +132s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:26:23 +147s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:26:23 +147s
    [step end] 02:26:23 +147s
    steps (s): 0=13 0b=8 0e=1 1=9 1e=1 1b=0 2=2 3=1 3d=5 3b=1 4=18 4c=1 4b=0 4w=0 4p=0 5=49 6=2 6b=6 7=0 7c=10 7d=3 7b=1 8=15 9=0 10=0 total=147
    KIT_B_FASTCOMPARE_1_GATES_PASS
