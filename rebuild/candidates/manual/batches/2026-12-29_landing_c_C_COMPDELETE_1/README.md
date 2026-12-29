# Landing c_C_COMPDELETE_1 (2026-12-29): LF, kit C_COMPDELETE_1 C_COMPDELETE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_COMPDELETE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 005b3613: LEAFEQ PASS (135 bytes, 11 relocations, map 1 lines)
    leaf equality 005ccf0e: LEAFEQ PASS (120 bytes, 9 relocations, map 1 lines)
    leaf equality 005ccffc: LEAFEQ PASS (120 bytes, 9 relocations, map 1 lines)
    leaf equality 005cdd86: LEAFEQ PASS (864 bytes, 48 relocations, map 1 lines)
    leaf equality 005d64dd: LEAFEQ PASS (477 bytes, 22 relocations, map 1 lines)
    leaf equality 00626e40: LEAFEQ PASS (1471 bytes, 61 relocations, map 3 lines)
    leaf equality 006276f0: LEAFEQ PASS (1260 bytes, 77 relocations, map 7 lines)
    [step 7b] 15:01:29 +281s
    owner link: 18 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=19; LNK2005 symbols or definers gained 0
    [step 8] 15:01:30 +282s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 15:01:42 +294s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:01:42 +294s
    [step end] 15:01:42 +294s
    steps (s): 0=29 0b=9 0e=1 1=6 1e=1 1b=0 2=2 2b=2 3=1 3d=16 3b=2 4=22 4c=1 4d=0 4b=11 4w=0 4p=0 5=29 6=1 6b=139 7=0 7c=1 7d=7 7b=1 8=12 9=0 10=0 total=294
    KIT_C_COMPDELETE_1_GATES_PASS
