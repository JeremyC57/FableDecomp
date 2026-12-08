# BEH65 run uJF (land_scripted): the JackOfBladesFlash class unit (4 rows; unblocks nJF 0x0073A2E0)
| row | old self | new self (PDB) | sets |
|---|---|---|---|
| 0x008D7E60 | ??0CModeJackOfBladesFlash@NCreatureMode@@QAE@PAVCThing@@@Z (CThing*, row-local models; Leaf partial) | ??0CModeJackOfBladesFlash@NCreatureMode@@QAE@AAVCThing@@@Z | Ego_r 0x008191C0 + FableWin 0x02849430 |
| 0x008D7320 | ?AssignTarget_008d7320@CClass_008d7320@@QAEXPAVCBaseObject@@@Z (made-up) | ?SetTarget@CModeJackOfBladesFlash@NCreatureMode@@QAEXAAVCThingCreatureBase@@@Z | Ego_r 0x00818690 + FableWin 0x02849750 |
| 0x008C3260 | ??0CCountedPointer_008c2d70@@QAE@PAX@Z (stand-in) | ??0?$CCountedPointer@VCModeJackOfBladesFlash@NCreatureMode@@@@QAE@PAVCModeJackOfBladesFlash@NCreatureMode@@@Z | FableWin 0x02A145E0 (one PDB) |
| 0x008C0C00 | ?FinishAction@CCreatureAction_JackFlash@@UAEXXZ (unchanged self; the binder) | same | Ego_r + FableWin |
- 0x008D7E60: the uCG 0x0073FCE0 modeunits form on the SHARED engine/NCreatureMode_CModeJackOfBladesFlash.h (not a row-local class: the header exists and
  three landed rows include it), through the new add-only opt-in FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT (Alloc, ctor, GetAnimFilter, [no destructor: retail's 0x008E3720 is the implicit one],
  OnDeactivate, SetTarget). Typed CModeBase view + CMODESTANDBASE_PASS22_VTABLE / ACTIVATE / DEACTIVATE + the existing JACK_FLASH_FRAME_PASS29 (FrameUpdate):
  ??_7CModeJackOfBladesFlash@NCreatureMode@@6B@ 12 / 12 OK, slot 0 ??_G bytes EQ (30) to 0x008E3700. The ??_7 binding line already had the NCreatureMode
  spelling (witness 008d7e60): no ??_7 respell, no census needed.
- 0x008D7320: the landed CTCBoastingPosition::SetBoastingPodium 0x008147D0 form (`PTarget = &target;`, CINTELLIGENTPOINTER_ASSIGN, complete CThingCreatureBase).
- 0x008C3260: the landed 0x00718A00 form (explicit instantiation of engine/CCountedPointer.h's (T*) ctor, DELETEDATA_DECL_ONLY); the stored deleter
  0x008C2D70 binds ?DeleteData@?$CCountedPointer@VCModeJackOfBladesFlash@NCreatureMode@@@@SIXPAX@Z (FableWin 0x02A14910, one PDB; precedent: the
  JackOfBladesScream deleter 0x008C2D60).
- 0x008C0C00: the landed 0x008C4990 form, all on shared headers (was row-local CCombatActionBase / CCreatureAction_JackFlash / mode / CThingAICreature
  models): CCreatureAction_JackFlash.h VIRTUAL_MODEL on CCombatActionBase.h MELEE + CCreatureActionBase.h PCREATURE, CThingAICreature.h DRAINED
  (SuspendAI), CCountedPointer.h VISIBLE_CALLED_CTOR, CTCCreatureModeManager.h ADDMODEPOINTER. EQ 270 first try.
- TABLE_CHANGES (4 replace): ctor / SetTarget / CCountedPointer ctor (witness 008c0c00), Destroy_008c2d70 -> DeleteData (witness 008c3260). multi-target 22 -> 22.
- Catalog relabels (relabel.tsv): 0x008D7320 (was CMode::SetTarget), 0x008C3260 (was CCountedPointer_008c2d70). No descriptive_names line touched.
- DERIVED_TABLE_CHANGES_proposed.tsv: 5 slot lines (witness 008d7e60; GetType / FrameUpdate / GetAnimFilter / OnActivate / OnDeactivate), PDB spellings,
  slotscreen ok 5 / 5, none bound anywhere yet; the ??_E slot-0 line is not proposed.
## Gates
- Destructor (advisor probe): a draft declared `virtual ~CModeJackOfBladesFlash();` (FableWin-only ??1). Dropped: retail 0x008E3720 sits in the inline cluster
  after GetType / GetAnimFilter / ??_G, Ego_r has no ??1, and the ctor object's IMPLICIT ??1 COMDAT matches 0x008E3720 instruction for instruction (14, relocs
  masked: ~CBaseIntelligentPointer x3 from +0x90 down, ~CCharString, the CAnimFilterBase vptr store, jmp ~CModeStandBase). Regraded (s2).
- vland --recheck-landed, strict headers + strict leaf (logs/vland_s2.log; vland_s1.log = the draft with the declared dtor): RELOCATION_MATCH + PASS 4 / 4, no WARN.
- pk_all (logs/pk_s2_main.txt = main HEAD /home/user/FableDecomp bindings; logs/pk_s2_post.txt = this run's tables applied): NEQ 0 on all four objects, both
  sides (008d7e60 EQ 10 plus the implicit ??1CModeJackOfBladesFlash COMDAT NOADDR (0x008E3720 has no binding), 008d7320 EQ 2, 008c3260 EQ 0, 008c0c00 EQ 6 incl. the CCountedPointer ctor 78 and DeleteData copies).
- vtgate2 (logs/vtgate2.txt): own vftable 12 / 12 OK. GATE2 BAD only on ??_7CAnimFilterBase slot 2 ??_GCAnimFilterBase (NF532-4 shape, symeq 2bac4ed7ec7e =
  HEAD's landed 0x0073FC10, compiled here); NOTE ??_G?$CIntelligentPointer@VCThingCreatureBase (03ac7e9d4ed9 = HEAD's landed 0x008D73E0 / 0x008D7430
  objects; retail's slot copy is a /Os pick). evidence/SYMEQ_pickany.txt.
- hdrcheck2: CHANGED NCreatureMode_CModeJackOfBladesFlash.h default=same, JACK_FLASH_FRAME_PASS29=same, new macro DIFF (HEADERS_TOUCHED.txt).
- Tracker (trksim2; also with the derived lines; also with nJF): exactly 4 moves (EXPECTED_MOVES.tsv): 0x008D7E60 / 0x008D7320 / 0x008C3260
  split_unknown -> agree_pdb, 0x008C2D70 standin -> agree_pdb (the binding-only deleter address).
- Witness (witsim): 4 / 4 RELOCATION_MATCH, 0 rows miss a pair; control reproduced 5 / 5. With nJF (work/uJFn): 5 / 5, 0 miss, control 6 / 6.
- land_check pre (no-claim copy, logs/REPORT_pre_noclaim.md): PASS. holds.py: no T3 line, lock or open claim on the 4 rows.
- Tests: the four HEAD behaviour copies re-declared to the PDB signatures (CThing& ctor, CThingCreatureBase& SetTarget, DeleteData); no linked test.
- Not run: wsweep / LINK_R52.
