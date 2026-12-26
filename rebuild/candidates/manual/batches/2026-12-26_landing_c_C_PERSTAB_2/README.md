# Landing c_C_PERSTAB_2 (2026-12-26): LF, kit C_PERSTAB_2 C_PERSTAB_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_PERSTAB_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00614af0: LEAFEQ PASS (682 bytes, 13 relocations, map 1 lines)
    leaf equality 00619050: LEAFEQ PASS (105 bytes, 2 relocations, map 3 lines)
    leaf equality 00619220: LEAFEQ PASS (103 bytes, 4 relocations, map 2 lines)
    leaf equality 006193b0: LEAFEQ PASS (104 bytes, 4 relocations, map 2 lines)
    leaf equality 006194a0: LEAFEQ PASS (184 bytes, 6 relocations, map 3 lines)
    leaf equality 00619710: LEAFEQ PASS (188 bytes, 14 relocations, map 11 lines)
    leaf equality 006197d0: LEAFEQ PASS (188 bytes, 14 relocations, map 11 lines)
    [step 7b] 09:30:20 +130s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:30:21 +131s
    moves 15 expected 15
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:30:33 +143s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:30:33 +143s
    [step end] 09:30:33 +143s
    steps (s): 0=18 0b=1 0e=0 1=3 1e=1 1b=0 2=1 2b=2 3=1 3d=37 3b=7 4=11 4c=0 4d=0 4b=0 4w=0 4p=0 5=10 6=2 6b=31 7=0 7c=1 7d=3 7b=1 8=12 9=0 10=0 total=143
    KIT_C_PERSTAB_2_GATES_PASS
