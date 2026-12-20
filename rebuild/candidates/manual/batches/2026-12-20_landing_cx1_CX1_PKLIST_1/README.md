# Landing cx1_CX1_PKLIST_1 (2026-12-20): LF, kit CX1_PKLIST_1 CX1_PKLIST_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_PKLIST_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c09bd0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c09be0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c09c00: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00c09c20: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 01:54:24 +236s
    leaf equality 00c098b0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c09e00: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 01:54:27 +239s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 01:54:28 +240s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:54:44 +256s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:54:44 +256s
    [step end] 01:54:44 +256s
    steps (s): 0=15 0b=4 0e=1 1=4 1e=1 1b=0 2=2 3=2 3d=33 3b=11 4=17 4b=0 4w=0 4p=0 5=22 6=6 6b=112 7=1 7c=4 7d=3 7b=1 8=16 9=0 10=0 total=256
    KIT_CX1_PKLIST_1_GATES_PASS
