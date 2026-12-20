# Landing cx1_CX1_PKLIST_5 (2026-12-20): LF, kit CX1_PKLIST_5 CX1_PKLIST_5

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_PKLIST_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c47770: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c47790: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 02:19:03 +223s
    leaf equality 00c475e0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c475f0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c476f0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c47800: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 02:19:05 +225s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=7; LNK2005 symbols or definers gained 0
    [step 8] 02:19:06 +226s
    moves 18 expected 18
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:19:18 +238s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:19:18 +238s
    [step end] 02:19:18 +238s
    steps (s): 0=13 0b=8 0e=1 1=4 1e=1 1b=0 2=2 3=1 3d=30 3b=15 4=18 4b=0 4w=0 4p=0 5=31 6=9 6b=83 7=1 7c=5 7d=2 7b=1 8=12 9=0 10=0 total=238
    KIT_CX1_PKLIST_5_GATES_PASS
