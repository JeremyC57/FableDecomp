# Landing cx1_CX1_CODASRC_1 (2026-12-20): LF, kit CX1_CODASRC_1 CX1_CODASRC_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_CODASRC_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c44250: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 11:57:38 +197s
    leaf equality 00c3cf40: LEAFEQ PASS (92 bytes, 8 relocations, map 7 lines)
    leaf equality 00c3cfa0: LEAFEQ PASS (3 bytes, 0 relocations, map 1 lines)
    leaf equality 00c3cfb0: LEAFEQ PASS (8 bytes, 0 relocations, map 1 lines)
    leaf equality 00c3cfc0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c42d60: LEAFEQ PASS (98 bytes, 7 relocations, map 5 lines)
    [step 7b] 11:57:40 +199s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 11:57:41 +200s
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:57:51 +210s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:57:51 +210s
    [step end] 11:57:51 +210s
    steps (s): 0=9 0b=4 0e=0 1=4 1e=0 1b=1 2=0 3=1 3d=16 3b=12 4=11 4b=0 4w=0 4p=0 5=12 6=6 6b=119 7=0 7c=1 7d=2 7b=1 8=10 9=0 10=0 total=210
    KIT_CX1_CODASRC_1_GATES_PASS
