# Landing ne_NE3_SLOT_1 (2026-12-22): LF, kit NE3_SLOT_1 NE3_SLOT_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_SLOT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c36800: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c37f90: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c37fb0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c45160: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c46a30: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 02:19:18 +1326s
    leaf equality 007275b0: LEAFEQ PASS (4 bytes, 0 relocations, map 1 lines)
    [step 7b] 02:19:21 +1329s
    owner link: 45 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=37; LNK2005 symbols or definers gained 0
    [step 8] 02:19:22 +1330s
    moves 45 expected 45
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:19:40 +1348s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:19:40 +1348s
    [step end] 02:19:40 +1348s
    steps (s): 0=21 0b=33 0e=1 1=11 1e=1 1b=1 2=3 3=2 3d=12 3b=54 4=62 4b=0 4w=1 4p=0 5=139 6=2 6b=935 7=0 7c=46 7d=3 7b=1 8=18 9=0 10=0 total=1348
    KIT_NE3_SLOT_1_GATES_PASS
