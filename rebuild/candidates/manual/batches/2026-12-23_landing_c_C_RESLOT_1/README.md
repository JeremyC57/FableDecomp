# Landing c_C_RESLOT_1 (2026-12-23): LF, kit C_RESLOT_1 C_RESLOT_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_RESLOT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00f07b80: LEAFEQ PASS (842 bytes, 37 relocations, map 1 lines)
    leaf equality 00f081e0: LEAFEQ PASS (440 bytes, 22 relocations, map 1 lines)
    leaf equality 00f08e90: LEAFEQ PASS (961 bytes, 48 relocations, map 1 lines)
    leaf equality 00f09cd0: LEAFEQ PASS (1942 bytes, 63 relocations, map 1 lines)
    leaf equality 00f0b130: LEAFEQ PASS (1606 bytes, 106 relocations, map 1 lines)
    leaf equality 00f0ef60: LEAFEQ PASS (1823 bytes, 70 relocations, map 1 lines)
    [step 7b] 17:24:45 +289s
    owner link: 63 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 17:24:47 +291s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 32
    [step 9] 17:25:00 +304s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:25:00 +304s
    [step end] 17:25:00 +304s
    steps (s): 0=11 0b=15 0e=1 1=13 1e=0 1b=1 2=2 2b=1 3=1 3d=0 3b=1 4=28 4c=0 4d=0 4b=0 4w=0 4p=0 5=73 6=97 6b=16 7=0 7c=0 7d=28 7b=2 8=13 9=0 10=0 total=304
    KIT_C_RESLOT_1_GATES_PASS
