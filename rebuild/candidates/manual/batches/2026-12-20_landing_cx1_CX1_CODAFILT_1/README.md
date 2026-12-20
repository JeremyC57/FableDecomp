# Landing cx1_CX1_CODAFILT_1 (2026-12-20): LF, kit CX1_CODAFILT_1 CX1_CODAFILT_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_CODAFILT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c44720: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 00c44760: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 00c447a0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 00c44800: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    [step 7d] 12:13:57 +179s
    leaf equality 00c43420: LEAFEQ PASS (116 bytes, 0 relocations, map 1 lines)
    leaf equality 00c434a0: LEAFEQ PASS (143 bytes, 0 relocations, map 1 lines)
    [step 7b] 12:13:58 +180s
    owner link: 10 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:13:59 +181s
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:14:10 +192s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:14:10 +192s
    [step end] 12:14:10 +192s
    steps (s): 0=11 0b=6 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=6 3b=12 4=11 4b=5 4w=0 4p=0 5=16 6=0 6b=102 7=0 7c=4 7d=1 7b=1 8=11 9=0 10=0 total=192
    KIT_CX1_CODAFILT_1_GATES_PASS
