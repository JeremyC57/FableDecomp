# Landing c_C_PGUI_1 (2026-12-27): LF, kit C_PGUI_1 C_PGUI_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PGUI_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00438990: LEAFEQ PASS (129 bytes, 8 relocations, map 1 lines)
    leaf equality 00438a20: LEAFEQ PASS (126 bytes, 8 relocations, map 1 lines)
    leaf equality 00438aa0: LEAFEQ PASS (525 bytes, 46 relocations, map 1 lines)
    leaf equality 0043a080: LEAFEQ PASS (542 bytes, 32 relocations, map 1 lines)
    leaf equality 0043a380: LEAFEQ PASS (332 bytes, 20 relocations, map 2 lines)
    leaf equality 0043b570: LEAFEQ PASS (3661 bytes, 223 relocations, map 1 lines)
    leaf equality 0043cb60: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    [step 7b] 20:55:38 +176s
    owner link: 13 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=14; LNK2005 symbols or definers gained 0
    [step 8] 20:55:39 +177s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:55:52 +190s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:55:52 +190s
    [step end] 20:55:52 +190s
    steps (s): 0=17 0b=8 0e=0 1=5 1e=0 1b=0 2=2 2b=1 3=2 3d=16 3b=3 4=37 4c=0 4d=0 4b=10 4w=0 4p=0 5=30 6=3 6b=31 7=0 7c=0 7d=11 7b=1 8=13 9=0 10=0 total=190
    KIT_C_PGUI_1_GATES_PASS
