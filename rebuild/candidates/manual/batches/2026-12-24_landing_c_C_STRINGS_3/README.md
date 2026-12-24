# Landing c_C_STRINGS_3 (2026-12-24): LF, kit C_STRINGS_3 C_STRINGS_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_STRINGS_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00566530: LEAFEQ PASS (27 bytes, 3 relocations, map 2 lines)
    leaf equality 00566550: LEAFEQ PASS (19 bytes, 2 relocations, map 2 lines)
    leaf equality 006f8fc0: LEAFEQ PASS (19 bytes, 2 relocations, map 2 lines)
    leaf equality 00754b90: LEAFEQ PASS (20 bytes, 2 relocations, map 2 lines)
    leaf equality 007699e0: LEAFEQ PASS (19 bytes, 2 relocations, map 2 lines)
    leaf equality 00cb6000: LEAFEQ PASS (19 bytes, 2 relocations, map 2 lines)
    leaf equality 00cb6400: LEAFEQ PASS (19 bytes, 2 relocations, map 1 lines)
    [step 7b] 02:15:37 +213s
    owner link: 15 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=13; LNK2005 symbols or definers gained 0
    [step 8] 02:15:37 +213s
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:15:48 +224s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:15:48 +224s
    [step end] 02:15:48 +224s
    steps (s): 0=12 0b=5 0e=1 1=5 1e=0 1b=1 2=2 2b=2 3=1 3d=5 3b=2 4=11 4c=1 4d=0 4b=0 4w=0 4p=0 5=19 6=0 6b=137 7=0 7c=1 7d=7 7b=0 8=11 9=0 10=0 total=224
    KIT_C_STRINGS_3_GATES_PASS
