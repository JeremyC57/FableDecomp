# Landing c_C_PRIMTAB_4 (2026-12-26): LF, kit C_PRIMTAB_4 C_PRIMTAB_4

Prepared and gated by the agent (`pending/2026-12-23_c/C_PRIMTAB_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bdb220: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00bdb260: LEAFEQ PASS (130 bytes, 8 relocations, map 1 lines)
    leaf equality 00bdb310: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00bdb400: LEAFEQ PASS (370 bytes, 17 relocations, map 2 lines)
    leaf equality 00bdb5a0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00b7a8b0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00b7ae00: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 21:58:44 +162s
    owner link: 25 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=10; LNK2005 symbols or definers gained 0
    [step 8] 21:58:45 +163s
    moves 13 expected 13
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:58:58 +176s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:58:58 +176s
    [step end] 21:58:58 +176s
    steps (s): 0=17 0b=4 0e=1 1=5 1e=1 1b=0 2=2 2b=2 3=1 3d=12 3b=6 4=18 4c=0 4d=0 4b=11 4w=0 4p=0 5=32 6=23 6b=18 7=0 7c=1 7d=8 7b=1 8=13 9=0 10=0 total=176
    KIT_C_PRIMTAB_4_GATES_PASS
