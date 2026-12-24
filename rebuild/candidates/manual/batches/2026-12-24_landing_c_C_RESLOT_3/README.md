# Landing c_C_RESLOT_3 (2026-12-24): LF, kit C_RESLOT_3 C_RESLOT_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_RESLOT_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    HOME_CHANGE 004aaee0 NODUPLICATES -> ANY, as measured (EXTRA_RULES.md, 2026-12-23 "every change of a row's COMDAT selection is reported": inline in retail's header (expanded at 0x00EF5272 to 0x00EF5297; global_console.obj supplies it in both PDBs))
    leaf equality 004aaee0: LEAFEQ PASS (20 bytes, 0 relocations, map 1 lines)
    leaf equality 00d2c810: LEAFEQ PASS (1901 bytes, 79 relocations, map 2 lines)
    leaf equality 00dd6440: LEAFEQ PASS (1116 bytes, 51 relocations, map 2 lines)
    leaf equality 00ece460: LEAFEQ PASS (908 bytes, 43 relocations, map 2 lines)
    leaf equality 00ef5200: LEAFEQ PASS (592 bytes, 26 relocations, map 1 lines)
    [step 7b] 16:29:42 +152s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 16:29:43 +153s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 16:29:55 +165s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:29:55 +165s
    [step end] 16:29:55 +165s
    steps (s): 0=12 0b=3 0e=0 1=2 1e=1 1b=0 2=1 2b=2 3=1 3d=12 3b=1 4=9 4c=0 4d=0 4b=60 4w=0 4p=0 5=7 6=5 6b=34 7=0 7c=0 7d=2 7b=1 8=12 9=0 10=0 total=165
    KIT_C_RESLOT_3_GATES_PASS
