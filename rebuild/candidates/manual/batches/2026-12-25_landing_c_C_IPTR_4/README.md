# Landing c_C_IPTR_4 (2026-12-25): LF, kit C_IPTR_4 C_IPTR_4

Prepared and gated by the agent (`pending/2026-12-23_c/C_IPTR_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00959a60: LEAFEQ PASS (388 bytes, 19 relocations, map 4 lines)
    leaf equality 0095a2c0: LEAFEQ PASS (159 bytes, 10 relocations, map 1 lines)
    leaf equality 0095e260: LEAFEQ PASS (199 bytes, 12 relocations, map 1 lines)
    leaf equality 0095e900: LEAFEQ PASS (752 bytes, 26 relocations, map 1 lines)
    leaf equality 00966930: LEAFEQ PASS (349 bytes, 27 relocations, map 2 lines)
    leaf equality 00970ab0: LEAFEQ PASS (168 bytes, 8 relocations, map 1 lines)
    leaf equality 00979d80: LEAFEQ PASS (258 bytes, 13 relocations, map 5 lines)
    [step 7b] 22:56:54 +403s
    owner link: 77 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 22:56:56 +405s
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:57:09 +418s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:57:09 +418s
    [step end] 22:57:09 +418s
    steps (s): 0=13 0b=12 0e=1 1=6 1e=1 1b=0 2=4 2b=2 3=1 3d=10 3b=9 4=43 4c=0 4d=0 4b=0 4w=0 4p=0 5=115 6=84 6b=71 7=0 7c=1 7d=29 7b=2 8=13 9=0 10=0 total=418
    KIT_C_IPTR_4_GATES_PASS
