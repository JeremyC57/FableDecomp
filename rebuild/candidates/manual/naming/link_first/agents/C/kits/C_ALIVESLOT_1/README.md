# C_ALIVESLOT_1: two guards on the shared classes, seven functions around the filter IsTargettedAtThing, and the eight files that wrote a copy of its constructor, and CTCVillage::SetGuardWarningHero, 19 rows

Account C link-first kit, from the coordinator's lists of short class tables and of stand-in names. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Two rows keep one unused copy that is not the bytes of its home.** 0x00DA6D50 and 0x00DA7830 write a copy of `~CIsThingAlive` (`??1CIsThingAlive@NScript@@UAE@XZ`, home 0x00E241B0, one home, one spelling, no overload). Nothing in the two objects uses it. The emulator's verdict is **same_dead, not same**: the one difference is the word at +0 of the object that is gone, 0x012C2FF4 in the home and 0x012C32F0 in the copy. HEAD's copy, 14 bytes, was already another one; the new one has 73. The two lines stand in DIFFCOPY_REF.tsv, accepted by the coordinator; proof in logs/control/emu_00e241b0.txt.
- **The two rows also keep a used wrong copy that HEAD has already.** The class table 0x012C32F0 of the two objects points to their own copy of the deleting destructor `??_GCIsThingAlive@NScript@@UAEPAXI@Z`, 39 bytes; its home 0x00CDF160 has 45. The copy lacks the last store, the class table 0x012C2FF4 of the abstract base. It is byte for byte HEAD's copy. The cure is the same one that the first point needs, an abstract base without `novtable`, and with that the row itself is no longer equal. Open work.
- **0x006AF290 is another filter than HEAD says.** HEAD has it as `CMessageEventFilter_IsOriginatedByThing(const CThing *)`. FableWin.pdb has no such constructor. It has `CMessageEventFilter_IsTargettedAtThing(const CThing &)` in message_event_filters.cpp, line 63, in front of IsOriginatedByThing, line 74, whose home is 0x006AF2B0. The callers agree: the bound filter that each of them hands on names IsTargettedAtThing. For every row the target of each constructor call was read in Fable.exe and compared with the name that the object calls at the same place: 17 calls, all right (logs/control/filters.txt).
- **Eight rows are here only because of that constructor.** 0x00919A70, 0x0092A3F0, 0x00930480, 0x00947E20, 0x00968460, 0x00968510 and 0x0096DF50 wrote a pick-any copy of it from the header, which cannot stand beside the real function. One switch that the header has already declares it only. 0x0122A2F0 includes the file of 0x0092A3F0 and is built and tested again; its text does not change.
- **0x00919A70 needs more than that switch.** With the constructor declared only, its frame was 4 bytes too small. It is equal again when the bodies of AIAction_WaitForMessageCallback 0x0091A670 and FindMostRecentMessage 0x0091A5B0 are in view, as they are for 0x00968460; in Fable.exe they stand next to this function. No flag and no pragma.
- **Two scoped `#pragma inline_depth(0)` stay in the two guards**, 0x00DA6D50 and 0x00DA7830. Both stand in shared headers and are used by landed rows. Each file says in its `// Inline-budget:` line which calls need them. The plain text was tried first, then /d2inlT and /d2inlS; none is equal.
- **0x00933280 is `CTCVillage::SetGuardWarningHero(CThingAICreature *)`.** All three PDBs have it. HEAD had it as `CClass_00933280::AssignTarget_00933280(CBaseObject *)`, and its caller 0x009331E0 called it `SetCriminalHandler`, a name that no PDB has. FableWin.pdb has it in tc_village.hpp, line 246, so it is written in the class: it becomes pick-any (HOME_CHANGE.tsv) and is built from the file of 0x009331E0. Fable.exe calls it from two places only, 0x00932CB1 and 0x0093323D, both in that source file.
- **Two shared headers change.** engine/CQ_MinionClifftopChaseScript.h gets two new classes behind a switch of their own, and one branch is opened for that switch too. engine/CTCVillage.h gets the body of SetGuardWarningHero behind a switch. The two other rows that read that block, 0x00932B50 and 0x007B3120, do not take the assignment of the intelligent pointer from the header, so with the body in view they would write a copy in other bytes; they keep the declaration, and their objects are the ones of HEAD.

## 1. What changes

19 rows. 3 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ALIVESLOT_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006AF290 | `CMessageEventFilter_IsOriginatedByThing::CMessageEventFilter_IsOriginatedByThing(CThing...` | `CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(CThing const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00933280 | `void CClass_00933280::AssignTarget_00933280(CBaseObject *)` | `void CTCVillage::SetGuardWarningHero(CThingAICreature *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00969760 | `long CAIStateGroupBase::WaitForMessageEvent(long, CFilter_Bind2 const &, CMessageEvent ...` | `EAIActionReturn CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_IsTargettedAtThing>>(EAIActionRepeat...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00811340 | `bool CTCEntityEvents::HasEventOfType(NEntityEvents::EEventType) const` | 0x0092C5A0 |
| 0x008D46D0 | `CMessageEvent const * CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessag...` | 0x0091CDC0, 0x00922600, 0x009226B0, 0x0092C5A0, 0x00969760 |
| 0x0123E7E0 | `const CIntelligentPointer<CThingAICreature>::`vftable'` | 0x00933280, 0x009683A0 |

**Catalog.** Module of two rows (CATALOG_EDITS.tsv); no row changes its flags: 0x006AF290 CMessageEventFilter_IsOriginatedByThing -> CMessageEventFilter_IsTargettedAtThing, 0x00933280 _unattributed -> CTCVillage.

**Not a plain rename.** Five functions look for a message that is aimed at a thing, but their texts asked for one that comes from a thing, because 0x006AF290 had the name of the other filter. In a linked program such a file binds the right address under the wrong name. And two guard scripts wrote a class table of CIsThingAlive with fewer slots than Fable.exe has at 0x012C32F0. The class table 0x0123E7E0 had three names, two of them from local classes in 0x009683A0 and 0x00933280. The kit has 19 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01231710 | `CBaseClass` | 1 | - | - | 1 | 0 | 0x00DA6D50 0x00DA7830 |
| 0x01238C8C | `CScriptThing` | 79 | 76 | 74, 75 | 79 | 0 | 0x00DA6D50 0x00DA7830 |
| 0x0123E7E0 | `CIntelligentPointer<CThingAICreature>` | 1 | 1 | 0 | 1 | 0 | 0x0092A3F0 0x009331E0 0x00933280 0x009683A0 0x0122A2F0 |
| 0x012C32F0 | `NScript::CIsThingAlive` | 3 | 2 | 2 | 3 | 0 | 0x00DA6D50 0x00DA7830 |

**Renamed homes.** 3 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x006AF290 | `??0CMessageEventFilter_IsOriginatedByThing@@QAE@PBVCThing@@@Z` | `??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z` |
| 0x00969760 | `?WaitForMessageEvent@CAIStateGroupBase@@QAEJJABUCFilter_Bind2@@PAPBVCMessageEvent@@@Z` | `??$AIAction_WaitForMessageCallback@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsTargettedAtThing@@@@PAPBVCMessageEvent@@@Z` |
| 0x00933280 | `?AssignTarget_00933280@CClass_00933280@@QAEXPAVCBaseObject@@@Z` | `?SetGuardWarningHero@CTCVillage@@QAEXPAVCThingAICreature@@@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x006AF290 | CMessageEventFilter_IsOriginatedByThing | none |
| 0x0091CDC0 | CAIBrain CBaseIntelligentPointer CFilter_Bind2 CIntelligentPointer CMainGameComponent CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing CMessageEventManager CReactToNoiseView CTCPerceiveThing CThing CThingAICreature CThingBuilding CWorld pair | none |
| 0x00922600 | CAIBrain CAIStateGroupBase CAIStateGroupBaseW CAIStateGroup_Drunk CBaseIntelligentPointer CFilter_Bind2 CFilter_Bind3 CMessageEventFilter_HasExtraData CMessageEventFilter_IsForThing CMessageEventFilter_IsOfType CMessageEventFilter_IsTargettedAtThing CMessageEventManager CTCDrunk CThing CWorld | none |
| 0x009226B0 | CAIBrain CAIBrainX CAIStateGroupBase CAIStateGroupBaseW CAIStateGroup_Drunk CBaseIntelligentPointer CFilter_Bind2 CFilter_Bind3 CMessageEventFilter_HasExtraData CMessageEventFilter_IsForThing CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing CMessageEventManager CTCDrunk CThing CWorld | none |
| 0x0092C5A0 | CAIBrain CAIStateGroupBase CAIStateGroup_GoToBed CAIStateGroup_MinionSleep CBaseIntelligentPointer CFilter_Bind2 CIntelligentPointer CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing CMessageEventManager CModeBase CTCCreatureModeManager CTCModeManager42 CTCVillageMember CThing CWorld | none |
| 0x009331E0 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionGuardReactToCriminal CTCVillage CTCVillageMember | none |
| 0x00933280 | CBaseIntelligentPointer CClass_00933280 CIntelligentPointer | none |
| 0x009683A0 | CAIBrain CAIStateGroupBase CAIStateGroup_TavernKeeper CFilter_Bind2 CFilter_Bind3 CIntelligentPointerCreature CMessageEvent CMessageEventFilter_IsOfType CMessageEventFilter_IsOriginatedByThing | none |
| 0x00969760 | CAIStateGroupBase CBrain CMessageEventManager CWorld | none |
| 0x00DA6D50 | CCPPointerImp CEntityScriptBase CGameScriptInterface CIsThingAlive CPredicateBase CQ_MinionClifftopChaseScript CRGBColour CScriptThing CScriptThingView | none |
| 0x00DA7830 | CEntityScriptBase CGameScriptInterface CIsThingAlive CPredicateBase CQ_MinionClifftopChaseScript CRGBColour CScriptThing CScriptThingView | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CQ_MinionClifftopChaseScript.h | FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_GUARDFIGHTERS | CQ_MinionClifftopChaseScript.h: the entity scripts CBalverineFightingGuard and CCorneredGuard, 0x24 bytes each, and the constructor of the spawned function that the sibling guard has already | 0x00DA6D50 0x00DA7830 |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_SETGUARDWARNINGHERO_BODY | CTCVillage.h: the body of SetGuardWarningHero, written in the class | 0x009331E0 |

**Cures tried for the unused copy.**

Cures tried for 0x00DA6D50 0x00E241B0: the abstract base without `novtable` (the copy is then right, 84 bytes, but Main is 1160 bytes, not 1159, or it calls the constructor of the base; no limit was swept on this row, see 0x00DA7830); the destructor under `inline_depth(0)`, plain, `__forceinline`, or written at the end of the file (the copy then has 14 bytes as at HEAD, but the copy of the deleting destructor 0x00CDF160 that the class table uses has then 30 bytes; at HEAD and in the kit it has 39, its home 45); `~CScriptThing` written at the end of the file (no change); only declared: Main has 1157 bytes, and the deleting destructor in the table 0x012C32F0 calls it, which Fable.exe's does not.
Cures tried for 0x00DA7830 0x00E241B0: the abstract base without `novtable` (the copy is then right, 84 bytes, but Main is 1276 bytes, not 1269, or it calls the constructor of the base; `/d2inlT40` to `/d2inlT130` and `/d2inlS20` to `/d2inlS200` do not help); the destructor under `inline_depth(0)`, plain, `__forceinline`, or written at the end of the file (the copy then has 14 bytes as at HEAD, but the copy of the deleting destructor 0x00CDF160 that the class table uses has then 30 bytes; at HEAD and in the kit it has 39, its home 45); `~CScriptThing` written at the end of the file (no change); only declared: Main has 1255 bytes, and the deleting destructor in the table 0x012C32F0 calls it, which Fable.exe's does not.

**The copies of the filter constructor and the owner's rule** (does the name have more than one function in Fable.exe?). At the row's own call Fable.exe goes to 0x006AF290 in every row; FableWin.pdb has two constructors of this filter: `(const CThing &)`, message_event_filters.cpp line 63, and `(unsigned __int64)`, written in the header, message_event_filters.hpp line 62. 0x006AF290 is the first: it reads the number at +0x18 of the thing it gets and returns with `ret 4`; the other one gets the number itself, 8 bytes on the stack. The name has one home. FindMostRecentMessage, which 0x0091CDC0, 0x00922600, 0x009226B0 and 0x0092C5A0 call, is 0x008D46D0; 0x009683A0 calls 0x00969760.

**What each row looks for.**

| Row | Function | Message |
|---|---|---|
| 0x0091CDC0 | `CAIStateGroup_MinionReactToNoise::IsRunnable` | somebody deals with the noise in the creature's home already |
| 0x00922600 | `CAIStateGroup_Drunk::IsRunnable` | the player interacts with the creature |
| 0x009226B0 | `CAIStateGroup_Drunk::IsStillValid` | the same |
| 0x0092C5A0 | `CAIStateGroup_MinionSleep::IsStillValid` | an attack on the creature, asked only when it has a village |
| 0x009683A0 | `CAIStateGroup_TavernKeeper::GetPaymentRequest` | a payment request to the tavern keeper |

**0x00969760 gets its real name**, `CAIStateGroupBase::AIAction_WaitForMessageCallback` with the filter "of this type and aimed at this thing". Both PDBs have it. Its only caller in Fable.exe is 0x009683D8, in 0x009683A0, and it calls 0x008D46D0. The body is the one engine/CAIStateGroupBase.h has already, so the row is an instantiation of the template and becomes pick-any. 0x0091A670 is the same template with three filters, another function.

**The two guards.** Both PDBs have the two entity scripts with the same members; the shared header now holds them. FableWin.pdb has the functions in q_minionclifftopchase.hpp, lines 644 to 683 and 875 to 932, in the class. The rows stay definitions of their own, as at HEAD. The class table has the slots of 0x012C32F0, by name. The file's own copy of the deleting destructor 0x00CDF160 in slot 2 is the one of HEAD, see the second point on top.

**Copies.** 0x0092C5A0 asks for the mode manager and for the entity events by their type, because the shorter forms would write copies of 0x005CC447 and 0x005D86E5 in other bytes than their rows. 0x009683A0 takes the switch with which the deleting destructor of CIntelligentPointer<CThingAICreature>, 0x004D6931, is built for size as in its row.

**0x009331E0 on the shared headers.** OnReplace had local classes CTCVillage, CTCVillageMember, CAIBrain and CAIStateGroupBase. It now asks the creature for its CTCVillageMember, and the village for GuardWarningHero, +0xDC. No flag and no pragma. The same object holds SetGuardWarningHero with the 74 bytes of Fable.exe and calls it, as Fable.exe does. The switch that builds the deleting destructor 0x004D6931 for size is taken here too. With this row and 0x009683A0 the class table 0x0123E7E0 has one name.

**0x00EF87D0 is not in the kit.** It has the third short table of the list. Its base constructor calls did not come out in any form that was tried, so it stays as it is.

**Tests.** Fifteen rows get a new test: 0x006AF290, 0x00919A70, 0x0091CDC0, 0x00922600, 0x009226B0, 0x0092A3F0, 0x0092C5A0, 0x00930480, 0x00933280, 0x009331E0, 0x00947E20, 0x009683A0, 0x00968460, 0x00968510 and 0x00969760. Each links the object of its row and runs the function. The old tests of the rows with a call of the filter constructor and of 0x00933280 and 0x009331E0 ran a copy of the text. The tests of 0x00DA6D50, 0x00DA7830 and 0x0122A2F0 are the landed ones with small changes: what the object of the row has itself now goes out of the test, and what it calls new gets a trap. 131 controls were run on these eighteen, each with one error in the function or in a shared header, and the tests failed on every one of them. The test of 0x0096DF50 stays as it is.

**Comments.** The head comments of the eleven rows with a new text are written anew. Seven more rows get the switch and a short remark beside it.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00933280, 0x009683A0, 0x00DA6D50, 0x00DA7830.
- Slot names against the homes: all 270 slots of the 9 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00DA6D50: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 39 bytes)
  - 0x00DA7830: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 39 bytes)
- Unused copies that differ from their home, not the same as at HEAD (accepted, DIFFCOPY_REF.tsv; see the first point on top): `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0, 84 bytes) in 0x00DA6D50 and 0x00DA7830, 14 bytes at HEAD, 73 now.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??$GetTC@VCTCCreatureModeManager@@@CThing@@QAE_NPAPAVCTCCreatureModeManager@@@Z` (home 0x005CC447) in 0x0096DF50

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00811340: 0x00664C60, 0x0091E700, 0x00938960, 0x00963810; 0x008D46D0: 0x008D04E0, 0x0097D360; 0x0123E7E0: 0x0094D480, 0x00960F80, 0x00968BC0, 0x00968E00.
- 0x00DA6D50 and 0x00DA7830: the used copy of the deleting destructor 0x00CDF160 and the unused one of `~CIsThingAlive` 0x00E241B0, see the first two points on top.
- 0x00EF87D0 keeps its local classes and its short class table.
- The test of 0x0096DF50 runs a copy of the text. A test cannot link its object: the class CCreatureAction_ScreamerIntoAggressive stands in an unnamed namespace, so the names of its two virtual functions in the object depend on the path of the file.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 19.
- Behaviour tests (`logs/kit_tests.log`): 19 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 19 rows pass, 0 stop.
- Call targets (step 4c): C_ALIVESLOT_1: 423 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 1 funclet rows left out
- Row data (step 4d): C_ALIVESLOT_1: 19 rows read, 42 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 19 row objects, 0 clashes; 9 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ALIVESLOT_1 renamed homes 9 call sites 26 groups to look at 0
- Local classes (`local_models.py`): 18 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 511 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 5**, which lists the 2 unused copies of DIFFCOPY_REF.tsv; harmless_copy.py of the gate allows each of them. Every other step is clean.
- **Selection change (step 7d).** 2 homes, 0x00969760, 0x00933280, go from strong to pick-any: 1 template function or member of a class template (0x00969760), 1 with the reason in HOME_CHANGE.tsv (0x00933280).
- Full gate, all steps, on this stage: GATES_PASS on f531a6f0bd (`logs/land_check.log`).

## Landing

- Queue subject: land: the filter constructor 0x006AF290 is CMessageEventFilter_IsTargettedAtThing, its callers say so, and two guard scripts stand on the shared classes; SetGuardWarningHero gets its name (19 rows)
- Body: 0x006AF290 was landed as the constructor of another message filter (IsOriginatedByThing, taking a pointer). FableWin.pdb has it as CMessageEventFilter_IsTargettedAtThing(const CThing &), in message_event_filters.cpp, line 63. The five functions that called it under the old name, or called FindMostRecentMessage under a made-up one, now stand on the shared headers, and 0x00969760 gets its PDB name. Eight other files wrote a copy of the constructor from the header; they now only declare it. Two guard scripts of the clifftop quest had a local class CIsThingAlive with a class table that was too short; they use the shared classes now. 0x00933280 stood under a made-up class and function name; it is CTCVillage::SetGuardWarningHero, and its caller 0x009331E0 stands on the shared headers now. Fifteen rows get a new test.
