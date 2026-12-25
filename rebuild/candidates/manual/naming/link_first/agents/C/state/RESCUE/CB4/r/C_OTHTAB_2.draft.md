# C_OTHTAB_2: animation states and entity events write whole class tables, 56 landed rows

Account C kit (builder CB4), built from the edits of order 2 of the list of faulty class tables, group OTHER: the animation states and the entity events. Built at BASESHA. Gated at GATEDSHA. Seven shared headers get opt-in switches, off by default (add-only, no layout changes): engine/C3DAnimationBlendState.h, engine/CEnginePrimitiveSimulationInfo.h, engine/NEntityEvents_CEventDied.h, engine/NEntityEvents_CEventFiredShot.h, engine/NEntityEvents_CEventHeroHasBeenSpottedStealing.h, engine/NEntityEvents_CEventHitBase.h and engine/NEntityEvents_CEventVillagerInteraction.h. Five event classes that had no shared header get one, in the form of engine/NEntityEvents_CEventOpenedChest.h: CEventTalkedToAnyone, CEventHeroHasBeenSpottedPickpocketing, CEventHeroHasBeenSpottedPickingLock, CEventChildHurtGoToMother and CEventCutSceneAnimEvent. Their members come from the class records of Ego_r.pdb, their virtual functions from the class table in Fable.exe and the PDB names. `CEventBase` is the five-slot class of engine/NEntityEvents_CEventCreatureCharging.h everywhere.

**Problem.** These rows were landed with small local classes. The base class of the entity events had one slot in them where Fable.exe has five, the animation states had one or two of six, and some callees had a made-up name.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES

2. **Not plain renames.** These homes change their signature, their class or what they are, each by the PDB line and by the bytes:

| Home | Was | Now |
|---|---|---|
| 0x00710900 | `CHitLocation::~CHitLocation` | `C3DAnimationTransitionState::~C3DAnimationTransitionState`, reached from slot 0 of its table 0x01265144 |
| 0x0070CAD0, 0x0070CC70 | `CAnimSet::GetLastMeshAnim`, `CAnimSet::GetStartMeshAnim` | `GetStartMeshAnim`, `GetEndMeshAnim`: the first reads the previous percentage and alpha, the second the current ones, and Start stands before End in both PDBs |
| 0x00811BE0 | `CEventHitBase::~CEventHitBase`, not virtual | the same, virtual (both PDBs) |
| 0x0083AF30 | `CEventHitBy(CHitParameters*)`, no namespace | `NEntityEvents::CEventHitBy(const CHitParameters&)` |
| 0x0083B0F0, 0x00812320, 0x009825A0 | plain functions that call a `Dtor` | the deleting destructors of `CEventHitBy`, `CEventHitBySpecialAbility` and `CEventVillagerInteraction`, slot 0 of tables 0x01272FA8, 0x012723F0 and 0x012995A8 |
| 0x00982320 | constructor with `void*` and a local counted pointer | the PDB form with `CThingAICreature*` and `const CDefPointer<const CVillagerInteractionsDef>&` |
| 0x009825C0 | `CEvent_009825c0::~CEvent_009825c0` | the destructor of `CEventVillagerInteraction` |

3. **A wrong member read, corrected.** 0x00811760, the constructor of `CEventHitBase`, read the pointer at +0x58 of `CHitParameters` as the thing that hits. The layout of the class (Ego_r.pdb, landed header) has `PThingHitting` at +0x50 and `PWeapon` at +0x58. So the constructor asks whether the weapon is a shot, and if it is, takes the weapon of the shot (`CTCShotDefinitionBase::GetPWeapon` 0x007BEFF0; the row called a made-up class `CTCWeaponHolder_77`). The bytes are the same.

4. **Functions of one file.** 0x0069FE60 (`CCreatureAction_UseObject::PerformAction`) has the constructor 0x006A0750 of `CEventItemUsed` expanded, and 0x008448E0 (`CCreatureAction_OpenChest::PerformAction`) that of `CEventOpenedChest`, 0x0084B080. Each pair is one unit now: the constructor is a plain function defined before its caller, the compiler expands it, and there is one strong definition. 0x00915290 (`CAIStateGroup_KidHurtSelfRunToMother::SendMessageToMother`) has the constructor 0x009156C0 of `CEventChildHurtGoToMother` expanded; that constructor is an inline member of the class (next item), so the row uses the opt-in FABLE_RETAIL_CEVENTCHILDHURTGOTOMOTHER_CTOR_FORCEINLINE, and 0x009156C0 is the copy the compiler leaves beside it. 0x00811760, 0x00811BE0 and 0x00811C30 are one unit too: the deleting destructor of `CEventHitBase` has the destructor expanded in Fable.exe.

5. **Homes that become pick-any (rule of 2026-12-19).** 0x00710900 `~C3DAnimationTransitionState`, 0x00A3D460 `~CSharedData` and 0x009825C0 `~CEventVillagerInteraction`. For each: the type records of Ego_r.pdb and FableWin.pdb mark the destructor as compiler-generated; the source has the implicit form; the function stores no class table of its own; no copy outside the kit differs.

6. **An inline constructor that becomes pick-any: 0x009156C0** `CEventChildHurtGoToMother::CEventChildHurtGoToMother` (on the MAY list). In FableWin.pdb the object file of this state group has the functions of the .cpp file first (up to `SendMessageToMother` 0x01410390; the inline `GetPChild` 0x01410370 stands just before that one) and then the constructor 0x01410630, `GetType` 0x014106B0, `StatGetType`, `IsReadyToDie` 0x014106E0, the deleting destructor 0x014106F0 and the destructor 0x01410730: the functions of the class body. Fable.exe has the same order. Ego_r.pdb has the six functions of the group and no symbol for the constructor. Fable.exe has no call of it and no table entry. A plain constructor in the .cpp file was tried too: the compiler does not expand it in 0x00915290 (129 to 141 bytes instead of 185).

7. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x006A0750 | 0x0069FE60 |
| 0x007108E0 | 0x00A3BE70 |
| 0x00811BE0 | 0x00811760 |
| 0x00811C30 | 0x00811760 |
| 0x00812320 | 0x00811830 |
| 0x0083B0F0 | 0x0083AF30 |
| 0x0084B080 | 0x008448E0 |
| 0x009156C0 | 0x00915290 |
| 0x009825A0 | 0x00982320 |
| 0x009825C0 | 0x00982320 |
| 0x00A3D440 | 0x00A3C1A0 |
| 0x00B84070 | 0x00B81E00 |

8. **42 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/C3DAnimationStateAlpha.h, engine/CIVCountedPointeeBase.h, fable_compiler.h, rebuild_abi.h | 6: 0x00A3CB90 0x00A3CBE0 0x00A3CC30 0x00A3D190 0x00A3D570 0x00A9F0D0 |
| engine/NEntityEvents_CEventDied.h | 2: 0x00669300 0x00669360 |
| engine/NEntityEvents_CEventCutSceneAnimEvent.h | 2: 0x00694020 0x006957E0 |
| engine/NEntityEvents_CEventTriggered.h | 2: 0x0069FE60 0x0083CF20 |
| engine/C3DAnimationTransitionState.h, engine/CAnimSet.h | 2: 0x0070CAD0 0x0070CC70 |
| engine/C3DAnimationTransitionState.h | 2: 0x00710900 0x00A3BE70 |
| engine/NEntityEvents_CEventTalkedToAnyone.h | 2: 0x0084B100 0x0084B150 |
| engine/NEntityEvents_CEventHeroHasBeenSpottedPickpocketing.h | 2: 0x008AB7B0 0x008AB810 |
| engine/NEntityEvents_CEventHeroHasBeenSpottedPickingLock.h | 2: 0x008AB840 0x008AB8A0 |
| engine/NEntityEvents_CEventHeroHasBeenSpottedStealing.h | 2: 0x008AB8D0 0x008AB930 |
| engine/NEntityEvents_CEventFiredShot.h | 2: 0x008BFE20 0x008BFE80 |
| engine/NEntityEvents_CEventChildHurtGoToMother.h | 2: 0x00915290 0x00915720 |
| engine/CAnimSet.h | 1: 0x0070C900 |
| engine/CBaseObject.h, engine/CThing.h, engine/NEntityEvents_CEventHitThing.h | 1: 0x008110A0 |
| engine/C3DVector.h, engine/CDefClassBase.h, engine/CDefPointer.h, engine/CHitParameters.h, engine/CIntelligentPointer.h, engine/CMaterialDef.h, engine/CThing.h, engine/NEntityEvents_CEventHitBase.h, engine/NThingShot_CTCShotDefinitionBase.h, fable_string.h | 1: 0x00811760 |
| engine/CThing.h, engine/NEntityEvents_CEventHitBy.h, fable_string.h | 1: 0x0083AF30 |
| engine/NEntityEvents_CEventOpenedChest.h | 1: 0x008448E0 |
| engine/CBaseObject.h, engine/CThing.h, engine/NEntityEvents_CEventReceivedMoney.h | 1: 0x0084AE00 |
| engine/NEntityEvents_CEventTalkedTo.h | 1: 0x0084AF90 |
| engine/NEntityEvents_CEventKillLocked.h | 1: 0x0087FED0 |
| engine/CDefPointer.h, engine/CDefString.h, engine/CHitParameters.h, engine/CIntelligentPointer.h, engine/CThing.h, engine/CThingAICreature.h, engine/CVillagerInteractionsDef.h, engine/NEntityEvents_CEventHitBase.h, engine/NEntityEvents_CEventVillagerInteraction.h, engine/NEntityEvents_EEventType.h, fable_compiler.h, fable_string.h | 1: 0x00982320 |
| engine/C3DAnimationBlendState.h, engine/C3DAnimationState.h, engine/CIVCountedPointeeBase.h, engine/CIVCountedPointer.h, fable_compiler.h, rebuild_abi.h | 1: 0x00A3C260 |
| engine/C3DAnimationStateAlpha.h, engine/CIVCountedPointeeBase.h, rebuild_abi.h | 1: 0x00A3D060 |
| engine/C3DAnimationBlendState.h, rebuild_abi.h | 1: 0x00A3D460 |
| engine/CIVCountedPointeeBase.h, rebuild_abi.h | 1: 0x00A6D550 |
| engine/CEnginePrimitiveSimulationInfo.h, fable_compiler.h, rebuild_abi.h | 1: 0x00B81E00 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB; every new name is (raw search of Ego_r.pdb, Ego_d.pdb and FableWin.pdb).

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. There are none.

**Rows (56)**


**Own functions.** All 56 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** 0x0084B010 (constructor of `CEventExpressionPerformedTo`) and 0x009041A0 still write table 0x01274240 without `GetLifeTime` 0x00810EE0; 0x008116D0, 0x0084AEE0 and 0x00812130 hold the table of `CEventShownItem` 0x012723D8. Both classes follow in the next table kit (C_OTHTAB_3), with 0x0084B690 and 0x0084B670.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: animation states and entity events write whole class tables, 56 rows (C_OTHTAB_2)`
- Body: `The constructors and deleting destructors of the entity events and the functions of the animation blend state stand on the shared headers, and the class tables they write have all slots of Fable.exe.`
