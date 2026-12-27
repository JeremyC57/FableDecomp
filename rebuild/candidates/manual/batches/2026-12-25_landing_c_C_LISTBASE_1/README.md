# Landing c_C_LISTBASE_1 (2026-12-25): LF, kit C_LISTBASE_1 C_LISTBASE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_LISTBASE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 007563e0: LEAFEQ PASS (51 bytes, 1 relocations, map 1 lines)
    leaf equality 00756d00: LEAFEQ PASS (1116 bytes, 75 relocations, map 8 lines)
    leaf equality 007ae3d0: LEAFEQ PASS (1104 bytes, 77 relocations, map 7 lines)
    leaf equality 008315c0: LEAFEQ PASS (2488 bytes, 150 relocations, map 1 lines)
    leaf equality 0088b0c0: LEAFEQ PASS (971 bytes, 63 relocations, map 2 lines)
    leaf equality 00998250: LEAFEQ PASS (786 bytes, 54 relocations, map 1 lines)
    leaf equality 00401620: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    [step 7b] 19:20:33 +229s
    owner link: 12 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 19:20:34 +230s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:20:49 +245s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:20:49 +245s
    [step end] 19:20:49 +245s
    steps (s): 0=16 0b=5 0e=0 1=4 1e=0 1b=1 2=2 2b=2 3=1 3d=85 3b=2 4=18 4c=1 4d=0 4b=0 4w=0 4p=0 5=31 6=7 6b=47 7=0 7c=1 7d=6 7b=1 8=15 9=0 10=0 total=245
    KIT_C_LISTBASE_1_GATES_PASS
