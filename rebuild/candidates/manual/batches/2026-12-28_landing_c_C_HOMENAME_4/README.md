# Landing c_C_HOMENAME_4 (2026-12-28): LF, kit C_HOMENAME_4 C_HOMENAME_4

Prepared and gated by the agent (`pending/2026-12-23_c/C_HOMENAME_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 20:39:36 +277s
    SELECTION_CHANGE 00819440 NODUPLICATES -> ANY NOT STATED (template) ??$__copy@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@PAU12@H@std@@YIPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
    SELECTION_CHANGE 00b95fa0 NODUPLICATES -> ANY NOT STATED (template) ??$__uninitialized_fill_n@PAV?$CCountedPointer@VCEngineSceneGrid@@@@IV1@@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@IABV1@ABU__false_type@0@@Z
    SELECTION_CHANGE 00b967c0 NODUPLICATES -> ANY NOT STATED (template) ??$__copy@PAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
    SELECTION_CHANGE summary: 5 rows measured, 2 unchanged, 3 changed, 0 not measured
    leaf equality 00b95fa0: LEAFEQ PASS (46 bytes, 0 relocations, map 1 lines)
    leaf equality 00b967c0: LEAFEQ PASS (115 bytes, 1 relocations, map 1 lines)
    [step 7b] 20:39:37 +278s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 20:39:38 +279s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:39:51 +292s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:39:51 +292s
    [step end] 20:39:51 +292s
    steps (s): 0=12 0b=1 0e=1 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=6 3b=4 4=11 4c=0 4d=0 4b=0 4w=1 4p=0 5=7 6=1 6b=222 7=0 7c=1 7d=1 7b=1 8=13 9=0 10=0 total=292
    KIT_C_HOMENAME_4_GATES_PASS
