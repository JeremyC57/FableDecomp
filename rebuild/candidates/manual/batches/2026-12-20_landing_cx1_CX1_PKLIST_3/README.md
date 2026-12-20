# Landing cx1_CX1_PKLIST_3 (2026-12-20): LF, kit CX1_PKLIST_3 CX1_PKLIST_3

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_PKLIST_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c3b2c0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c3b2e0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 02:14:00 +230s
    leaf equality 00c3acc0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c3adc0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c3b250: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c3b350: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 02:14:02 +233s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols or definers gained 0
    [step 8] 02:14:03 +234s
    moves 18 expected 18
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:14:14 +245s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:14:14 +245s
    [step end] 02:14:14 +245s
    steps (s): 0=15 0b=8 0e=1 1=5 1e=1 1b=0 2=3 3=1 3d=5 3b=20 4=22 4b=0 4w=0 4p=1 5=36 6=11 6b=95 7=1 7c=4 7d=3 7b=1 8=11 9=0 10=0 total=245
    KIT_CX1_PKLIST_3_GATES_PASS
