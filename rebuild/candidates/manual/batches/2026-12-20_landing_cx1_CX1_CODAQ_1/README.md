# Landing cx1_CX1_CODAQ_1 (2026-12-20): LF, kit CX1_CODAQ_1 CX1_CODAQ_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_CODAQ_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c44460: OBJEQ_RENAME PASS (1 map lines, 2 sections, 5 symbols)
    rename equality 00c44550: OBJEQ_RENAME PASS (2 map lines, 2 sections, 3 symbols)
    rename equality 00c72c40: OBJEQ_RENAME PASS (3 map lines, 8 sections, 14 symbols)
    [step 7d] 11:12:19 +177s
    leaf equality 00c3cf30: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    leaf equality 00c3cf40: LEAFEQ PASS (92 bytes, 8 relocations, map 6 lines)
    leaf equality 00c44430: LEAFEQ PASS (39 bytes, 0 relocations, map 1 lines)
    [step 7b] 11:12:21 +179s
    owner link: 16 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 11:12:22 +180s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:12:34 +192s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:12:34 +192s
    [step end] 11:12:34 +192s
    steps (s): 0=10 0b=6 0e=1 1=4 1e=1 1b=0 2=1 3=1 3d=34 3b=15 4=15 4b=0 4w=1 4p=0 5=27 6=2 6b=53 7=0 7c=6 7d=2 7b=1 8=12 9=0 10=0 total=192
    KIT_CX1_CODAQ_1_GATES_PASS
