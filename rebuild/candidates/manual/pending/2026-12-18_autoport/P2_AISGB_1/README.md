# Kit P2_AISGB_1: CAIStateGroupBase's AIAction_DoNothing, CreateItem and GetPlayerManager take their PDB spellings in 11 rows, 2 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:CAIStateGroupBase (symbol-map unit 005). Built at 67c34f06e3 with `respell_batch.py prep`
/ `build --headers` (11 rows proven, 11 renames, 2 self respells, 7 table lines, 0 left, tracker check matches 2 moves).

- **AIAction_DoNothing (0x0097E200).** Three binders declared it on their own local classes (`CAIStateGroupBaseA`, `CAIStateGroup_UsesSeat`,
  `DragonMethods`; `long` result). CAIStateGroup_WorkAtSchool::StandAndTalk 0x00942C70, CAIStateGroup_SitInPub::Update 0x0094B740 and
  CAIStateGroup_JackDragon::StayIdleAndTurnToFace 0x0094FEB0 now declare `EAIActionReturn AIAction_DoNothing()` protected on their local
  CAIStateGroupBase model (engine/fable_ai_action_enums.h). That is `?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ`,
  both PDBs, which the self and three other landed callers already spell. Code bytes unchanged.
- **CreateItem (0x008FD0A0).** The self row drops its local `CAIStateGroupBaseCreateItem::CreateItem(CCharString*, CCharString*)` for the
  header member `CAIStateGroupBase::CreateItem(const CCharString&, const CCharString&)` (engine/CAIStateGroupBase.h, retail branch with
  FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS + FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29; Ego_r.pdb / FableWin.pdb
  `?CreateItem@CAIStateGroupBase@@IAEXABVCCharString@@0@Z`, already bound by 0x0092A3F0). Leaf EQ, 266 bytes. CAIStateGroup_ApprenticeHero::
  PracticeSkills 0x0092A8A0 respells its `GiveCarriedObject` declaration to the base's protected CreateItem. Code bytes unchanged.
- **GetPlayerManager (0x008FCF90).** The self row (the opaque stand-in `C008fcf90::M()`) becomes `CPlayerManager& CAIStateGroupBase::
  GetPlayerManager() const` over engine/CAIStateGroupBase.h (AIACTIONS + SPEECH opt-in) and engine/CAIBrain.h (PlayerManager +0x20).
  Leaf EQ, 7 bytes. Ego_r.pdb / FableWin.pdb spell it `?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ`, and 0x00933310 /
  0x009162F0 already bind it. Five IsRunnable binders respell their `CPlayerManager* GetPPlayerManager()` declaration to the base's
  protected const member and call `GetPlayerManager().GetMainPlayer()`: HoverHornetQueenTakeDamage 0x0095AA60, HoverHornetQueen 0x0095B5A0,
  JackOfBlades Stage1/2/3 0x00972280 / 0x009723D0 / 0x009725B0. Code bytes unchanged.

**Left.** 0x008FCF90 stays split_fixable. Five binders still spell other names:
- 0x00911F00: a free `f1` stand-in.
- 0x00927C80 ShopkeeperWatchPlayer: on the header's retail branch without the AIACTIONS/SPEECH opt-ins.
- 0x009612F0 / 0x009614A0 / 0x00961550: the BanditKing state groups model `this` with no base class.

Each needs a model port, not a respell. Terminate 0x008FCF40 and PeekWorld 0x008FCFA0 binders are stand-in `_Methods` / fastcall
wrappers, also port work.

**Addresses taken.** 0097e200, 008fd0a0, 008fcf90 (lane C / P2).

**Moves (2).** 0097e200, 008fd0a0: split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: P2_AISGB_1, CAIStateGroupBase's AIAction_DoNothing, CreateItem and GetPlayerManager take their PDB spellings in their selves and 9 callers, 11 rows, 2 tracker moves (PLAN6 kit P2_AISGB_1)`
- Body: `Three binders move AIAction_DoNothing onto their local CAIStateGroupBase model with its EAIActionReturn result. The CreateItem and GetPlayerManager self rows drop their stand-in classes for the members engine/CAIStateGroupBase.h already declares, byte-equal, and ApprenticeHero::PracticeSkills plus five IsRunnable rows call them by their PDB names. Built at 67c34f06e3: 2 moves to agree_pdb.`
