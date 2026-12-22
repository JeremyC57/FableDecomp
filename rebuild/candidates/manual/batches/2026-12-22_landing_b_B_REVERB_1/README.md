# Landing b_B_REVERB_1 (2026-12-22): LF, kit B_REVERB_1 B_REVERB_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_REVERB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c88cd0: OBJEQ_RENAME PASS (1 map lines, 5 sections, 4 symbols)
    rename equality 00c88d10: OBJEQ_RENAME PASS (1 map lines, 7 sections, 7 symbols)
    rename equality 00c88d80: OBJEQ_RENAME PASS (1 map lines, 10 sections, 10 symbols)
    rename equality 012167d0: OBJEQ_RENAME PASS (18 map lines, 7 sections, 24 symbols)
    [step 7d] 23:02:09 +111s
    leaf equality 00c74360: LEAFEQ PASS (138 bytes, 12 relocations, map 6 lines)
    leaf equality 00c88a30: LEAFEQ PASS (9 bytes, 1 relocations, map 2 lines)
    [step 7b] 23:02:10 +112s
    owner link: 23 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 23:02:11 +113s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:02:23 +125s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:02:23 +125s
    [step end] 23:02:23 +125s
    steps (s): 0=11 0b=8 0e=1 1=4 1e=1 1b=1 2=3 3=1 3d=5 3b=10 4=12 4c=0 4b=5 4w=0 4p=0 5=26 6=7 6b=10 7=0 7c=6 7d=1 7b=1 8=12 9=0 10=0 total=125
    KIT_B_REVERB_1_GATES_PASS
