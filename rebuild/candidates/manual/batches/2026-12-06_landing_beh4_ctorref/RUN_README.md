# runs/ctorref (agent BEH4, 2026-12-06): DEF's two by-reference ctor respells (NAME_FIXES_QUEUE PRIORITY def5; coordinator hand-over)

land_scripted run dir, 2 rows, 2 units (worktree wt_BEH4 910a975ff6; orig/ equals repo 4ee81c6689 for both rows; every overlay header used here
equals the repo copy as its base).
- **0x008546C0** `??0CCreatureAction_SpiritAttack@@QAE@PAVCThingCreatureBase@@@Z` -> `??0CCreatureAction_SpiritAttack@@QAE@AAVCThingCreatureBase@@@Z`
  (Ego_r.pdb 0x00843A30 + FableWin.pdb 0x0287A740). Row moved off its row-local model onto engine/CCreatureAction_SpiritAttack.h (_TYPED +
  _PERFORMACTION + new add-only opt-in **_CTOR**) and engine/CCreatureActionBase.h (new add-only opt-in **FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR**:
  the base ctor 0x00693C70 `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@ABVCSoundPair@@JJ@Z`, Ego_r + FableWin, the landed row's Leaf),
  engine/CSoundPair.h unchanged. The _CTOR opt-in also declares the four overrides retail's vftable 0x01275D74 holds (Clone, Initialise,
  FinishAction (FableWin only), FrameUpdate), so the object's pick-any ??_7 carries retail's slot targets (evidence/vtslots_008546c0.txt). Leaf raw-equal to HEAD with no relocation renamed (HEAD already bound the base ctor by reference).
- **0x00843470** `??0CCreatureAction_LearnExpression@@QAE@PAVCThingPlayerCreature@@PAVCThing@@@Z` ->
  `??0CCreatureAction_LearnExpression@@QAE@AAVCThingPlayerCreature@@AAVCThing@@@Z` (Ego_r.pdb + FableWin.pdb). Row moved onto
  engine/CCreatureAction_LearnExpression.h (COPY_LIFETIME branch + new add-only opt-in **_CTOR**), engine/CCreatureActionBase.h (existing ANIMCTOR),
  engine/CThingPlayerCreature.h, CIntelligentPointer FORCEINLINE_CTOR. Leaf raw-equal to HEAD; two relocations now carry PDB spellings that are
  already bound: base ctor 0x00693B30 `..@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z` (was the stand-in `PAV..MMPAVCAnimationEntry`)
  and 0x006924B0 `?GetRandomAnimFromName@CCreatureActionBase@@KIABVCAnimationEntry@@ABVCThingCreatureBase@@ABVCCharString@@@Z` (was the global stand-in
  `?GetRandomLoadedAnim@@YI...`). The old spellings stay in the table (other witnesses; 34 landed rows still name GetRandomLoadedAnim).
- **Binders:** none landed (tracker: each ctor has only its self spelling; reloc_bindings has no line targeting either). The callers they unblock,
  DEF's CWorld::EASpiritAttack 0x00629A50 and CWorld::EAControlledCreatureLearnExpression 0x0062A9C0, are not authored here.
- This is a port onto headers (R522-7 port_onto_header), not a rename: the coordinator asked for the header opt-ins. Strict grade improves from
  HEADER_POLICY (HEAD) to RELOCATION_MATCH PASS with 0 WARN.
- Tests unchanged (standalone mirrors). No table change, no relabel, no descriptive line, no T3 line.
