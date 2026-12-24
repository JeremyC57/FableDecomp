# Landing c_C_CODASOURCE_1 (2026-12-24): LF, kit C_CODASOURCE_1 C_CODASOURCE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CODASOURCE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 13 rows measured, 12 unchanged, 1 changed, 0 not measured
    leaf equality 00c42dd0: LEAFEQ PASS (373 bytes, 14 relocations, map 4 lines)
    leaf equality 00c43b30: LEAFEQ PASS (505 bytes, 10 relocations, map 7 lines)
    leaf equality 00c44580: LEAFEQ PASS (42 bytes, 2 relocations, map 3 lines)
    leaf equality 00c449a0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c449c0: LEAFEQ PASS (178 bytes, 9 relocations, map 4 lines)
    leaf equality 01215310: LEAFEQ PASS (--eh: leaf 373 bytes, 2 tied and 0 named sections, 57 bytes, 19 relocations, 3 map lines used)
    [step 7b] 14:44:54 +141s
    owner link: 13 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 14:44:55 +142s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 14:45:07 +154s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:45:08 +155s
    [step end] 14:45:08 +155s
    steps (s): 0=18 0b=4 0e=0 1=20 1e=1 1b=0 2=3 2b=2 3=1 3d=11 3b=8 4=12 4c=0 4d=1 4b=4 4w=0 4p=0 5=14 6=3 6b=33 7=0 7c=3 7d=3 7b=1 8=12 9=1 10=0 total=155
    KIT_C_CODASOURCE_1_GATES_PASS
