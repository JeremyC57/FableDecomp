# Landing c_C_COUNTEDPTR_2 (2026-12-23): LF, kit C_COUNTEDPTR_2 C_COUNTEDPTR_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_COUNTEDPTR_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00af6d90: LEAFEQ PASS (122 bytes, 1 relocations, map 1 lines)
    leaf equality 00af7570: LEAFEQ PASS (328 bytes, 8 relocations, map 1 lines)
    leaf equality 00b8ef60: LEAFEQ PASS (149 bytes, 1 relocations, map 1 lines)
    leaf equality 00b8f950: LEAFEQ PASS (293 bytes, 4 relocations, map 1 lines)
    leaf equality 00b94bf0: LEAFEQ PASS (311 bytes, 8 relocations, map 1 lines)
    leaf equality 00b95aa0: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 00b96280: LEAFEQ PASS (119 bytes, 1 relocations, map 1 lines)
    [step 7b] 17:54:37 +260s
    owner link: 42 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 17:54:38 +261s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:54:56 +279s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:54:56 +279s
    [step end] 17:54:56 +279s
    steps (s): 0=14 0b=13 0e=1 1=23 1e=1 1b=0 2=2 2b=3 3=1 3d=1 3b=0 4=27 4c=0 4d=0 4b=0 4w=0 4p=1 5=91 6=5 6b=57 7=0 7c=1 7d=18 7b=1 8=18 9=0 10=0 total=279
    KIT_C_COUNTEDPTR_2_GATES_PASS
