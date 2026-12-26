# Landing c_C_RESWORLD_1 (2026-12-26): LF, kit C_RESWORLD_1 C_RESWORLD_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_RESWORLD_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00c2b130: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 02:53:55 +77s
    SELECTION_CHANGE summary: 6 rows measured, 6 unchanged, 0 changed, 0 not measured
    leaf equality 00c2b0d0: LEAFEQ PASS (76 bytes, 5 relocations, map 4 lines)
    leaf equality 00c2b120: LEAFEQ PASS (7 bytes, 1 relocations, map 1 lines)
    leaf equality 00c2b150: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 01213690: LEAFEQ PASS (--eh: leaf 76 bytes, 2 tied and 0 named sections, 54 bytes, 10 relocations, 4 map lines used)
    [step 7b] 02:53:57 +79s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 02:53:58 +80s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:54:10 +92s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:54:10 +92s
    [step end] 02:54:10 +92s
    steps (s): 0=11 0b=1 0e=0 1=3 1e=0 1b=1 2=1 2b=2 3=2 3d=15 3b=4 4=7 4c=1 4d=0 4b=0 4w=0 4p=0 5=13 6=4 6b=11 7=0 7c=0 7d=2 7b=1 8=12 9=0 10=0 total=92
    KIT_C_RESWORLD_1_GATES_PASS
