# Landing ne_E2_MODES_1 (2026-12-23): LF, kit E2_MODES_1 E2_MODES_1

Prepared and gated by the agent (`pending/2026-12-22_ne/E2_MODES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 008d7de0: LEAFEQ PASS (121 bytes, 10 relocations, map 2 lines)
    leaf equality 008d9220: LEAFEQ PASS (149 bytes, 8 relocations, map 5 lines)
    leaf equality 008d92c0: LEAFEQ PASS (137 bytes, 8 relocations, map 5 lines)
    leaf equality 008ddfb0: LEAFEQ PASS (202 bytes, 15 relocations, map 3 lines)
    leaf equality 008e1150: LEAFEQ PASS (550 bytes, 13 relocations, map 4 lines)
    leaf equality 008e1580: LEAFEQ PASS (234 bytes, 10 relocations, map 4 lines)
    leaf equality 008e72d0: LEAFEQ PASS (186 bytes, 16 relocations, map 1 lines)
    [step 7b] 19:46:54 +270s
    owner link: 33 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=8; LNK2005 symbols or definers gained 0
    [step 8] 19:46:55 +271s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:47:06 +282s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:47:06 +282s
    [step end] 19:47:06 +282s
    steps (s): 0=13 0b=11 0e=0 1=4 1e=1 1b=0 2=2 2b=2 3=1 3d=6 3b=10 4=42 4c=1 4d=0 4b=5 4w=0 4p=0 5=91 6=31 6b=33 7=0 7c=5 7d=11 7b=1 8=11 9=0 10=0 total=282
    KIT_E2_MODES_1_GATES_PASS
