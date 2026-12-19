# Landing cx1_CX1_PDBSELF_1 (2026-12-19): LF, kit CX1_PDBSELF_1 CX1_PDBSELF_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_PDBSELF_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0069fce0: OBJEQ_RENAME PASS (3 map lines, 25 sections, 33 symbols)
    rename equality 0072f9e0: OBJEQ_RENAME PASS (1 map lines, 18 sections, 26 symbols)
    rename equality 00773b20: OBJEQ_RENAME PASS (1 map lines, 9 sections, 19 symbols)
    rename equality 007eb110: OBJEQ_RENAME PASS (0 map lines, 33 sections, 44 symbols)
    [step 7d] 08:55:23 +126s
    leaf equality 006bf890: LEAFEQ PASS (7 bytes, 0 relocations, map 1 lines)
    leaf equality 007eabe0: LEAFEQ PASS (7 bytes, 0 relocations, map 1 lines)
    [step 7b] 08:55:24 +127s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 08:55:25 +128s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:55:34 +137s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:55:34 +137s
    [step end] 08:55:34 +137s
    steps (s): 0=8 0b=5 0e=0 1=2 1e=0 1b=0 2=1 3=1 3d=7 3b=5 4=12 4b=15 4w=0 4p=0 5=12 6=0 6b=53 7=0 7c=4 7d=1 7b=1 8=9 9=0 10=0 total=137
    KIT_CX1_PDBSELF_1_GATES_PASS
