# Landing b_B_NAVIF_1 (2026-12-22): LF, kit B_NAVIF_1 B_NAVIF_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_NAVIF_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 10:41:09 +85s
    rename equality 006cd970: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 006cda00: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 006cdae0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 006ce650: OBJEQ_RENAME PASS (2 map lines, 2 sections, 3 symbols)
    [step 7d] 10:41:12 +88s
    leaf equality 006cda50: LEAFEQ PASS (64 bytes, 1 relocations, map 1 lines)
    [step 7b] 10:41:13 +89s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:41:14 +90s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:41:26 +102s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:41:26 +102s
    [step end] 10:41:26 +102s
    steps (s): 0=12 0b=5 0e=1 1=3 1e=0 1b=1 2=1 3=1 3d=14 3b=3 4=13 4b=6 4w=0 4p=0 5=8 6=0 6b=16 7=0 7c=3 7d=1 7b=1 8=12 9=0 10=0 total=102
    KIT_B_NAVIF_1_GATES_PASS
