# Landing c_C_FILLINSERT_1 (2026-12-28): LF, kit C_FILLINSERT_1 C_FILLINSERT_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_FILLINSERT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b97cb0: LEAFEQ PASS (218 bytes, 6 relocations, map 4 lines)
    leaf equality 00b97e90: LEAFEQ PASS (300 bytes, 7 relocations, map 6 lines)
    leaf equality 00b98170: LEAFEQ PASS (88 bytes, 3 relocations, map 2 lines)
    leaf equality 00bcd660: LEAFEQ PASS (310 bytes, 5 relocations, map 5 lines)
    leaf equality 00bcdee0: LEAFEQ PASS (36 bytes, 1 relocations, map 1 lines)
    leaf equality 00f28100: LEAFEQ PASS (105 bytes, 2 relocations, map 3 lines)
    [step 7b] 13:15:07 +1232s
    owner link: 108 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=98; LNK2005 symbols or definers gained 0
    [step 8] 13:15:09 +1234s
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 4
    [step 9] 13:15:22 +1247s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 13:15:22 +1247s
    [step end] 13:15:22 +1247s
    steps (s): 0=20 0b=29 0e=2 1=13 1e=0 1b=1 2=3 2b=3 3=1 3d=210 3b=13 4=73 4c=0 4d=0 4b=494 4w=1 4p=0 5=206 6=44 6b=85 7=0 7c=25 7d=8 7b=2 8=13 9=0 10=0 total=1247
    KIT_C_FILLINSERT_1_GATES_PASS
