# Landing cx1_CX1_PDBSELF_5 (2026-12-19): LF, kit CX1_PDBSELF_5 CX1_PDBSELF_5

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_PDBSELF_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00bdc4f0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00bddd50: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    [step 7d] 23:16:01 +304s
    leaf equality 00af2910: LEAFEQ PASS (91 bytes, 5 relocations, map 1 lines)
    leaf equality 00bddb90: LEAFEQ PASS (102 bytes, 1 relocations, map 1 lines)
    leaf equality 00bddc00: LEAFEQ PASS (127 bytes, 1 relocations, map 1 lines)
    leaf equality 00bdf0d0: LEAFEQ PASS (33 bytes, 2 relocations, map 3 lines)
    [step 7b] 23:16:03 +306s
    owner link: 10 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 23:16:04 +307s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:16:14 +317s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:16:14 +317s
    [step end] 23:16:14 +317s
    steps (s): 0=68 0b=5 0e=1 1=9 1e=0 1b=0 2=2 3=1 3d=71 3b=11 4=15 4b=4 4w=0 4p=0 5=20 6=0 6b=93 7=0 7c=4 7d=2 7b=1 8=10 9=0 10=0 total=317
    KIT_CX1_PDBSELF_5_GATES_PASS
