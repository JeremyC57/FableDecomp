# Landing c_C_CRATETEAM_1 (2026-12-24): LF, kit C_CRATETEAM_1 C_CRATETEAM_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CRATETEAM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE 00cdb3c0 NODUPLICATES -> ANY stated in HOME_CHANGE.tsv ??1CCrateTeamManager@CQ_OrchardFarmRaidScript@NScript@@QAE@XZ
    SELECTION_CHANGE summary: 3 rows measured, 1 unchanged, 2 changed, 0 not measured
    HOME_CHANGE 00cdb360 NODUPLICATES -> ANY, as measured (EXTRA_RULES.md, 2026-12-23 "every change of a row's COMDAT selection is reported": 0x00DCC0C0 to 0x00DCC115 in 0x00DCC040 is the whole constructor, expanded in a loop over the two managers; nothing in Fable.exe calls 0x00CDB360)
    HOME_CHANGE 00cdb3c0 NODUPLICATES -> ANY, as measured (EXTRA_RULES.md, 2026-12-23 "every change of a row's COMDAT selection is reported": made by the compiler in Ego_r and FableWin (EXTRA_RULES.md, 2026-12-19), so it lands in implicit form)
    leaf equality 00cdb360: LEAFEQ PASS (94 bytes, 5 relocations, map 2 lines)
    leaf equality 00cdb3c0: LEAFEQ PASS (141 bytes, 7 relocations, map 1 lines)
    leaf equality 00dcc040: LEAFEQ PASS (242 bytes, 11 relocations, map 1 lines)
    [step 7b] 07:48:37 +64s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 07:48:38 +65s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:48:51 +78s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:48:51 +78s
    [step end] 07:48:51 +78s
    steps (s): 0=13 0b=3 0e=1 1=2 1e=1 1b=0 2=1 2b=1 3=2 3d=9 3b=2 4=6 4c=0 4d=0 4b=3 4w=0 4p=0 5=4 6=3 6b=11 7=0 7c=0 7d=2 7b=1 8=13 9=0 10=0 total=78
    KIT_C_CRATETEAM_1_GATES_PASS
