# Landing cx1_CX1_MTYPE_1 (2026-12-20): LF, kit CX1_MTYPE_1 CX1_MTYPE_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_MTYPE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00cb1bd0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00cb1d60: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 00cb1f70: OBJEQ_RENAME PASS (2 map lines, 2 sections, 4 symbols)
    rename equality 00cb2020: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    [step 7d] 09:43:45 +109s
    leaf equality 00cac4a0: LEAFEQ PASS (194 bytes, 10 relocations, map 5 lines)
    leaf equality 00cb1e50: LEAFEQ PASS (91 bytes, 2 relocations, map 2 lines)
    [step 7b] 09:43:46 +110s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:43:47 +111s
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:43:56 +120s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:43:56 +120s
    [step end] 09:43:56 +120s
    steps (s): 0=10 0b=2 0e=0 1=5 1e=1 1b=0 2=1 3=1 3d=18 3b=9 4=8 4b=0 4w=0 4p=0 5=11 6=0 6b=41 7=0 7c=2 7d=1 7b=1 8=9 9=0 10=0 total=120
    KIT_CX1_MTYPE_1_GATES_PASS
