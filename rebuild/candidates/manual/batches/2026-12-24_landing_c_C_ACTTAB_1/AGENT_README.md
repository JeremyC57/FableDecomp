# C_ACTTAB_1: class tables of 47 creature actions

Account C kit (builder CB3), from account A's list `name_risk/research/editors/ROWS_TABLES_B.tsv` (ED3) and A's drafts in `name_risk/research/RS2`. 47 rows. No shared header, no compiler flag and no function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at 977f866ed7, gated at da6a3a948a.

**Rows that are not the plain pattern.** The plain pattern is: the row's local class takes its base class from `engine/CCreatureActionBase.h` (two switches) and declares the virtual functions it has. 13 of the 47 rows are that and nothing else. These 34 have more (a row can stand in two lines):

| Rows | What else |
|---|---|
| 0x00693EF0 | the constructor of `CCreatureActionBase` itself: its own local class gets the whole virtual list, no shared header |
| 0x008D5020 0x008D5110 | the line `virtual ~CIntelligentPointer();` of the local template goes (section 1) |
| 0x008F57F0 | a helper in an anonymous namespace takes the place of a body of `Clone` (section 1) |
| 0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x00916710 0x00953A80 | the line `virtual ~X();` goes (section 1) |
| 0x00843A80 0x0087CDF0 0x0087CEC0 0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x008D5110 0x00953A80 | the class stands directly on `CBaseObject`: `engine/CBaseObject.h`, not `engine/CCreatureActionBase.h` |
| 0x0062F2C0 0x006DFB90 0x007ED700 0x0084C170 0x0084C340 0x0084C3E0 0x0084C490 0x0084C9A0 0x008551C0 0x008D63F0 0x00916710 | a copy constructor: one switch more, `FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR` |
| 0x0062D890 0x008425E0 0x00842A20 0x008D5020 | one switch more, `FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR` |
| 0x0069F230 0x00854610 0x00854660 | one switch more, `FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR` |
| 0x0062D890 0x0084C3E0 0x008BB8F0 0x008BB9A0 0x008BBCC0 0x008BBD80 0x008D5020 0x00976E80 | the shared `CCharString` in place of a local one |

**Rows that only include a file this kit edits.** Four, each the deleting destructor of the same class: 0x0084AAC0 (includes 0x00843A80), 0x0087E5C0 (0x0087CDF0), 0x008D6140 (0x008D5020), 0x00953960 (0x00953BC0). They are not rows of the kit. Compiled with HEAD's text and with the kit's, their own function is the same; of the rest only the class table changes, it is complete now. None of them has a line in `datum_witnesses.tsv`, `einit_anchors.tsv` or `einit_thunks.tsv`.

## 1. What changes, and why

**Problem.** Each row holds a short local class for a creature action. That class left out virtual functions that the class in Fable.exe has, or gave them placeholder names such as `v00`. The compiler then filled the class table (`??_7`) of the row's object with functions of the base class or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The class declares its virtual functions as FableWin.pdb's class record has them (one PDB; order, access and names), or it takes its base class from the shared header. Declarations only: no row gets a function body.

- `engine/CBaseObject.h` is included in 0x00843A80 0x0087CDF0 0x0087CEC0 0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x008D5110 0x00953A80.
- `engine/CCreatureActionBase.h` is included in 0x0062D890 0x0062F2C0 0x0069F230 0x006DFB90 0x007ED700 0x008425E0 0x00842A20 0x0084C170 0x0084C340 0x0084C3E0 0x0084C490 0x0084C9A0 0x00854610 0x00854660 0x008551C0 0x00855EE0 0x0085BCE0 0x008BB8F0 0x008BB9A0 0x008BBB40 0x008BBBA0 0x008BBCC0 0x008BBD80 0x008BE430 0x008C0300 0x008C5D40 0x008C9860 0x008CEF50 0x008CF020 0x008D5020 0x008D63F0 0x008E4F20 0x008E4F90 0x008F57F0 0x00916710 0x00953BC0 0x00976E80.
- Switch `FABLE_RETAIL_BASE_OBJECT` in 0x0062D890 0x0062F2C0 0x0069F230 0x006DFB90 0x007ED700 0x008425E0 0x00842A20 0x00843A80 0x0084C170 0x0084C340 0x0084C3E0 0x0084C490 0x0084C9A0 0x00854610 0x00854660 0x008551C0 0x00855EE0 0x0085BCE0 0x0087CDF0 0x0087CEC0 0x008BB8F0 0x008BB9A0 0x008BBB40 0x008BBBA0 0x008BBCC0 0x008BBD80 0x008BE430 0x008C0300 0x008C5D40 0x008C9860 0x008C9930 0x008CC5A0 0x008CEF50 0x008CF020 0x008CF0F0 0x008CF190 0x008D5020 0x008D5110 0x008D63F0 0x008E4F20 0x008E4F90 0x008F57F0 0x00916710 0x00953A80 0x00953BC0 0x00976E80: the retail form of `CBaseObject`, the root class, with its virtual destructor.
- Switch `FABLE_RETAIL_CCHARSTRING` in 0x0062D890 0x0084C3E0 0x008BB8F0 0x008BB9A0 0x008BBCC0 0x008BBD80 0x008D5020 0x00976E80: the shared `CCharString` in place of a local one.
- Switch `FABLE_RETAIL_CCREATUREACTIONBASE` in 0x0062D890 0x0062F2C0 0x0069F230 0x006DFB90 0x007ED700 0x008425E0 0x00842A20 0x0084C170 0x0084C340 0x0084C3E0 0x0084C490 0x0084C9A0 0x00854610 0x00854660 0x008551C0 0x00855EE0 0x0085BCE0 0x008BB8F0 0x008BB9A0 0x008BBB40 0x008BBBA0 0x008BBCC0 0x008BBD80 0x008BE430 0x008C0300 0x008C5D40 0x008C9860 0x008CEF50 0x008CF020 0x008D5020 0x008D63F0 0x008E4F20 0x008E4F90 0x008F57F0 0x00916710 0x00953BC0 0x00976E80: the retail form of the base class, with its whole virtual list.
- Switch `FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR` in 0x0062D890 0x008425E0 0x00842A20 0x008D5020: declares the constructor 0x00693B30 and `GetRandomAnimFromName` 0x006924B0, which these rows call.
- Switch `FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR` in 0x0062F2C0 0x006DFB90 0x007ED700 0x0084C170 0x0084C340 0x0084C3E0 0x0084C490 0x0084C9A0 0x008551C0 0x008D63F0 0x00916710: declares the copy constructor 0x0062EBC0, which these rows call.
- Switch `FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR` in 0x0069F230 0x00854610 0x00854660: declares the constructor 0x00693C70, which these rows call.

**0x008F57F0**, the copy constructor of `CCreatureAction_DragonSwoop`, held a body of `Clone` only to make the compiler write the constructor. With the PDB declaration that body would be a second `Clone` beside the landed one, 0x008F57C0. A helper that is not retail's, in an anonymous namespace, copies one object in its place; it is never called.

**Destructor lines (6 rows: 0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x00916710 0x00953A80).** The local class declared `virtual ~X();`, so its deleting destructor called a `~X` that Fable.exe does not have as a function. The line is gone; the compiler writes the destructor into the deleting destructor, as in Fable.exe.

**0x008D5020 and 0x008D5110.** Their local template declared `virtual ~CIntelligentPointer();`, so the copy of `??_G?$CIntelligentPointer@$$CBVCThing@@@@` called `??1?$CIntelligentPointer@$$CBVCThing@@@@UAE@XZ`, a name that no landed row defines. The line is gone; the copy now calls the destructor of the base class, 0x00A01C10, as Fable.exe does. The compiler also writes that destructor itself into both objects, as a 5-byte jump to the base class's; nothing refers to it, so the linker drops it.

**Effect, measured on the objects before and after** (every section except debug data)

- Class tables: 3563 slots in 47 rows name another function than before.
- The rows' own functions: no difference in any row.
- A name inside a copy changed: `??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z` in 0x008D5020 0x008D5110.
- Bytes of a copy changed: `??_GCCreatureAction_BanditKingStuckGetHit@@UAEPAXI@Z` in 0x008C9930.
- Bytes of a copy changed: `??_GCCreatureAction_BattleChargeImpact@@UAEPAXI@Z` in 0x008CF0F0.
- Bytes of a copy changed: `??_GCCreatureAction_BattleChargeMiss@@UAEPAXI@Z` in 0x008CF190.
- Bytes of a copy changed: `??_GCCreatureAction_DragonRearUpFull@@UAEPAXI@Z` in 0x00953A80.
- Bytes of a copy changed: `??_GCCreatureAction_PickUpGoods@@UAEPAXI@Z` in 0x00916710.
- Bytes of a copy changed: `??_GCCreatureAction_SummonerLightningOrbInto@@UAEPAXI@Z` in 0x008CC5A0.
- Left the objects: `??1CCombatActionBase@@QAE@XZ` (0x008BB8F0 0x008BB9A0 0x008BBB40 0x008BBBA0 0x008BBCC0 0x008BBD80); `??1CCombatActionBase@@UAE@XZ` (0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x00953A80); `?Clone@CCreatureAction_DragonSwoop@@QBEPAVCCreatureActionBase@@XZ` (0x008F57F0).
- Came into the objects: `??1?$CIntelligentPointer@$$CBVCThing@@@@UAE@XZ` (0x008D5020 0x008D5110); `??_GCCreatureActionHero180RunningTurn@@UAEPAXI@Z` (0x0085BCE0); `??_GCCreatureAction_Ambush@@UAEPAXI@Z` (0x008C0300); `??_GCCreatureAction_BanditKingStuck@@UAEPAXI@Z` (0x008C9860); `??_GCCreatureAction_BlockBase@@UAEPAXI@Z` (0x00855EE0); `??_GCCreatureAction_CastAssassinRush@@UAEPAXI@Z` (0x008CEF50); `??_GCCreatureAction_CastBattleCharge@@UAEPAXI@Z` (0x008CF020); `??_GCCreatureAction_CastPhysicalShieldSpell@@UAEPAXI@Z` (0x008BE430); `??_GCCreatureAction_CastWillDrainLifeSpell@@UAEPAXI@Z` (0x008BBB40 0x008BBBA0); `??_GCCreatureAction_CastWillHealLifeSpell@@UAEPAXI@Z` (0x008BBCC0 0x008BBD80); `??_GCCreatureAction_CastWillTurncoatSpell@@UAEPAXI@Z` (0x008BB8F0 0x008BB9A0); `??_GCCreatureAction_DragonSwoop@@UAEPAXI@Z` (0x008F57F0); `??_GCCreatureAction_FireMissileTest@@UAEPAXI@Z` (0x008D63F0); `??_GCCreatureAction_GiveMoneyToThing@@UAEPAXI@Z` (0x007ED700); `??_GCCreatureAction_JackFlash@@UAEPAXI@Z` (0x00976E80); `??_GCCreatureAction_PickUpThingAtTable@@UAEPAXI@Z` (0x0084C9A0); `??_GCCreatureAction_PlayAnimation@@UAEPAXI@Z` (0x008425E0 0x0084C340); `??_GCCreatureAction_PlayIntoLoopOutOfAnimation@@UAEPAXI@Z` (0x0084C3E0); `??_GCCreatureAction_PutDownThingAtTable@@UAEPAXI@Z` (0x00842A20); `??_GCCreatureAction_ScorpionChargeInto@@UAEPAXI@Z` (0x008C5D40); `??_GCCreatureAction_ScorpionTailPlunge@@UAEPAXI@Z` (0x008E4F90); `??_GCCreatureAction_ScorpionTailWithdraw@@UAEPAXI@Z` (0x008E4F20); `??_GCCreatureAction_ShopkeeperGetOut@@UAEPAXI@Z` (0x0084C170); `??_GCCreatureAction_ShowTrophy@@UAEPAXI@Z` (0x006DFB90); `??_GCCreatureAction_SpiritHitResponse@@UAEPAXI@Z` (0x00854610 0x008551C0); `??_GCCreatureAction_SpiritReturnToHero@@UAEPAXI@Z` (0x00854660); `??_GCCreatureAction_ThrowGameObject@@UAEPAXI@Z` (0x0062D890 0x0062F2C0); `??_GCCreatureAction_UseObject@@UAEPAXI@Z` (0x0069F230); `?CopyDragonSwoop@?A0x@@YAPAVCCreatureActionBase@@ABVCCreatureAction_DragonSwoop@@@Z` (0x008F57F0).

## 2. Evidence

- Every slot of every class table was read from Fable.exe by gate step 6, on the finished objects: 47 OK.
- Names: FableWin.pdb's class records (one PDB); A's proof per row stands in RS2 `PROVEN.tsv`.
- Checks before the gate, with the kit applied at e5d8e6e9fc: pre-check PASS; step 4: 51 of 51 rows; step 4c: 249 references, 0 BAD, 9 stand-in names as at HEAD; step 4d: 47 rows, 0 differ; step 6b: exit code 0, 0 clashes, 2 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 47 rows, 0 not PASS.

## 3. Counts by list entry

- `ROWS_TABLES_B.tsv`: 47 of its 1,132 rows.
- RS2 `SLOTS.tsv` (4,981 wrong slots): 48 belong to these objects, 48 are closed.
- Tracker: no predicted move (`EXPECTED_MOVES.tsv`).

## 4. Not checked, and left out

- 48 more rows of the list's actions are not in this kit.
  - 0x008AE2A0 0x00953D60 0x00977100: slot 0 names a deleting destructor whose landed function has another own name or other bytes.
  - 0x008B8260 0x008B8310: slot 12, `Initialise` 0x008B6520, is landed under a name of its own. 0x00953DF0: its new copy of `??_GCCreatureAction_DragonBurninateInto` would differ from 0x00953A40.
  - 0x00842370 0x008424F0 0x00842570 0x00842960 0x00842C70 0x008440C0 0x00865940 0x008ED650 0x00945410: with another editor at the moment.
  - 33 others: most tables still name functions that are landed under other names, so the names have to land first.
- The rows keep a local class. Where `engine/` has a header for it, the header kits of ED3's list come later.
- The order of functions in a linked image.

**Names still open: deleting destructors in slot 0.** The class tables of this kit name 23 deleting destructors whose landed function still has another own name (24 copies in 24 rows). Bytes and calls of every copy equal the landed function; only its name is open, so a link finds no home under the name of the slot. The class table proves each name. They are the next kit, C_ACTTAB_2.

| Landed function | Own name at HEAD | Name in slot 0 | Rows of this kit |
|---|---|---|---|
| 0x0062ED20 | `?CCreatureActionBase_scalar_deleting_destructor@@YIPAXPAVCCreatureActionBase@@HI@Z` | `??_GCCreatureActionBase@@UAEPAXI@Z` | 0x00693EF0 |
| 0x006A0880 | `?CCreatureAction_UseObject_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_UseObject@@UAEPAXI@Z` | 0x0069F230 |
| 0x007ED4E0 | `?CCreatureAction_GiveMoneyToThing_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_GiveMoneyToThing@@UAEPAXI@Z` | 0x007ED700 |
| 0x0084AAE0 | `??_GCPhysicsMeshInfo_Derived_0084aae0@@QAEPAXI@Z` | `??_GCCreatureAction_PlayIntoLoopOutOfAnimation@@UAEPAXI@Z` | 0x0084C3E0 |
| 0x0084AC40 | `?CCreatureAction_ShopkeeperGetOut_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ShopkeeperGetOut@@HI@Z` | `??_GCCreatureAction_ShopkeeperGetOut@@UAEPAXI@Z` | 0x0084C170 |
| 0x0084B540 | `?CCreatureAction_PickUpThingAtTable_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickUpThingAtTable@@UAEPAXI@Z` | 0x0084C9A0 |
| 0x008550C0 | `?CCreatureAction_SpiritHitResponse_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SpiritHitResponse@@HI@Z` | `??_GCCreatureAction_SpiritHitResponse@@UAEPAXI@Z` | 0x00854610 0x008551C0 |
| 0x00855D20 | `?CCreatureAction_BlockBase_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BlockBase@@HI@Z` | `??_GCCreatureAction_BlockBase@@UAEPAXI@Z` | 0x00855EE0 |
| 0x0085BC40 | `?CCreatureActionHero180RunningTurn_scalar_deleting_destructor@@YIPAXPAVCCreatureActionHero180RunningTurn@@HI@Z` | `??_GCCreatureActionHero180RunningTurn@@UAEPAXI@Z` | 0x0085BCE0 |
| 0x008C00E0 | `?CCreatureAction_Ambush_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_Ambush@@HI@Z` | `??_GCCreatureAction_Ambush@@UAEPAXI@Z` | 0x008C0300 |
| 0x008C9690 | `??_GCBase_0062e900_Derived_008c9690@@QAEPAXI@Z` | `??_GCCreatureAction_BanditKingStuck@@UAEPAXI@Z` | 0x008C9860 |
| 0x008C96F0 | `?CCreatureAction_BanditKingStuckGetHit_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_BanditKingStuckGetHit@@UAEPAXI@Z` | 0x008C9930 |
| 0x008CC450 | `?CCreatureAction_SummonerLightningOrbInto_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_SummonerLightningOrbInto@@UAEPAXI@Z` | 0x008CC5A0 |
| 0x008CED20 | `?CCreatureAction_CastAssassinRush_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_CastAssassinRush@@UAEPAXI@Z` | 0x008CEF50 |
| 0x008CED50 | `?CCreatureAction_CastBattleCharge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastBattleCharge@@HI@Z` | `??_GCCreatureAction_CastBattleCharge@@UAEPAXI@Z` | 0x008CF020 |
| 0x008CED90 | `??_GCBase_0062e900_Derived_008ced90@@QAEPAXI@Z` | `??_GCCreatureAction_BattleChargeImpact@@UAEPAXI@Z` | 0x008CF0F0 |
| 0x008CEDD0 | `??_GCBase_0062e900_Derived_008cedd0@@QAEPAXI@Z` | `??_GCCreatureAction_BattleChargeMiss@@UAEPAXI@Z` | 0x008CF190 |
| 0x008D60F0 | `?CCreatureAction_FireMissileTest_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_FireMissileTest@@UAEPAXI@Z` | 0x008D63F0 |
| 0x008E4C80 | `?CCreatureAction_ScorpionTailWithdraw_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionTailWithdraw@@HI@Z` | `??_GCCreatureAction_ScorpionTailWithdraw@@UAEPAXI@Z` | 0x008E4F20 |
| 0x008E4CA0 | `?CCreatureAction_ScorpionTailPlunge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionTailPlunge@@HI@Z` | `??_GCCreatureAction_ScorpionTailPlunge@@UAEPAXI@Z` | 0x008E4F90 |
| 0x008F56E0 | `?CCreatureAction_DragonSwoop_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonSwoop@@HI@Z` | `??_GCCreatureAction_DragonSwoop@@UAEPAXI@Z` | 0x008F57F0 |
| 0x00916610 | `?CCreatureAction_PickUpGoods_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_PickUpGoods@@UAEPAXI@Z` | 0x00916710 |
| 0x009538B0 | `?CCreatureAction_DragonRearUpFull_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCCreatureAction_DragonRearUpFull@@UAEPAXI@Z` | 0x00953A80 |

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 12 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 2 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 10.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?GetPItem@?$CIntelligentPointer@VCThing@@@@QBEPAVCThing@@XZ` | 0x00A01B50 | 9: 0x006DFB90 0x007ED700 0x0084C9A0 0x008BB8F0 0x008BB9A0 0x008BBCC0 0x008BBD80 0x008C5D40 0x008C9860 | none |
| `??1CAnimationEntry@@QAE@XZ` | 0x00450BBA | 1: 0x00843A80 | none |
| `??1CCombatActionBase@@UAE@XZ` | 0x0062E900 | 2: 0x0087CDF0 0x0087CEC0 | 0x0087CDF0 0x0087CEC0 |

## Landing
- Queue subject: `land: class tables of 47 creature actions (C_ACTTAB_1)`
- Body: `The local classes of these rows left out virtual functions, so 3563 slots of their class tables named a base class function or a placeholder. They are declared as FableWin.pdb has them, and the base class comes from the shared header where the row had one of its own (0x00693EF0, the constructor of that base class, keeps its class in the row). No own function changes its bytes; every table was read against Fable.exe.`
