# C_GSITAB_1: CGameScriptInterface's two class tables, the constructor and 23 overrides under their right names

Account C link-first kit, 29 rows, all edited.

**Claims.** Six rows (0x0089F9E0 0x0089F910 0x00890250 0x00896E60 0x0089DFF0 0x008913C0) stood with ED1, three (0x006E7150 0x006E7740 0x006E7D50) in the plan of D1; main moved them here.

**Open work, first.** The 29 tests are models: each runs a copy of its function that is written in the test, none links the row's object. They show nothing about the sources of this kit; the bytes do.

## What was wrong

- **24 rows had a symbol that is not the function's.** 23 of them are overrides in the class table of CGameScriptInterface 0x01260F0C, so 23 of its slots had no home under the right name. The last is 0x008ABBA0, see "On top".
- The constructor 0x006E7740 and the deleting destructors stood on local classes; no object had either of the two class tables in full.
- The sources of HEAD had 173 class definitions of their own (nested ones included).

## What to read

- **24 rows have a body of more than one line, or helper text:** 0x006E7740 0x0088EA50 0x00890250 0x00890710 0x008913C0 0x00896A30 0x00896E60 0x008985A0 0x0089AC10 0x0089B110 0x0089BCD0 0x0089BD90 0x0089D970 0x0089DC70 0x0089DD30 0x0089DF10 0x0089DFF0 0x0089E4C0 0x0089F910 0x0089F9E0 0x0089FBB0 0x008A0260 0x008A03F0 0x008A1890
- One row is one function with a body of one line on the shared class.
- 4 rows are thin: they include the file of another row (table below).

## What changes

- **0x006E7740 writes both class tables,** 0x01260F0C with 918 slots and 0x0126009C with 917. Every slot has the right function (tabchk.py). Slot 308 `AddLogBookEntry` had `long` as a stand-in for the enum `CHeroLogBook::CHeroLogBookEntry::ECategory` in both shared headers; the opt-in FABLE_RETAIL_CGAMESCRIPTINTERFACE_LOGBOOK_CATEGORY gives it the enum. Rows without the opt-in keep the stand-in.
- **The destructors of both classes and the constructor of the base are the compiler's.** The class records of Ego_r.pdb and FableWin.pdb mark them so. No row has a `??1` of either class: Fable.exe has them expanded in the deleting destructors.
- **One file for a class.** The thin rows include the file that makes VC7.1 write their function:

| file | thin rows |
|---|---|
| 0x006E7740 `CGameScriptInterface::CGameScriptInterface(CMainGameComponent& component, const CGameDefinitionManager& definitions, CWorld& world, CPlayerManager& players, CDisplayEngine& display)` | 0x006E7D50 0x006E7150 0x006E7180 |
| 0x008A03F0 `CGameScriptInterface::ClearThingBestEnemyTarget(const CScriptThing&) const` | 0x008ABBA0 |

- 0x006E7150, the base's constructor, has no caller and no table entry in Fable.exe. It is the copy that VC7.1 leaves beside the base's class table although the derived constructor has it expanded.
- **0x008ABBA0 is a thin row of 0x008A03F0,** which calls it.
- **These headers get opt-ins,** all off by default:

| header | opt-in | what it adds |
|---|---|---|
| engine/CGameScriptInterface.h, CGameScriptInterfaceBase.h | FABLE_RETAIL_CGAMESCRIPTINTERFACE_IMPLICIT_DTORS, ..._LOGBOOK_CATEGORY, ..._HEROSTHING | leaves the destructors to the compiler; the enum of slot 308; the member HeroSThing with its type |
| engine/CThing.h | FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE_HASTC, in place of FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE | `GetTCOfLeafType<T>` as FableWin.exe has it (0x01CDF5C0): HasTC, GetTC by reference, the compare of the class names, GFDebugPDynamicCast. The form that is there calls `GetTC<CTCBase>(id, ptc)`; with it 0x008A0260 and 0x008A03F0 would hold a copy of 0x005943A2 that differs (112 bytes, home 73). The body stands below the FABLE_RETAIL_ASSERT of line 636, because 0x008F18C0 takes `__LINE__` from this header |
| engine/CTCTargetingAI.h | FABLE_RETAIL_CTCTARGETINGAI_CLASSTYPENAME | the class name as text |
| engine/CTCTargetingBase.h | FABLE_RETAIL_CTCTARGETINGBASE_SCRIPTOVERRIDE | the declaration of 0x007F5890 and one setter |
| engine/CQuestManager.h | FABLE_RETAIL_CQUESTMANAGER_SETQUESTCARDOBJECTIVE, ..._CARDFROMSCRIPTNAME | two declarations |
| engine/CMessageEventManager.h | FABLE_RETAIL_CMESSAGEEVENTMANAGER_FOREACH | the declaration of the member template ForEachMessage |
| engine/CScriptConversationManager.h | FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ADDPERSONTOCONVERSATION | one declaration |
| engine/CTCGold.h, CTCTavernTable.h, CTCDExperienceOrb.h, CTCLight.h | ..._ADDGOLD, ..._SETAVAILABLEFORUSE, ..._SETTODECAYOVERTIME, ..._ISOVERRIDDEN | one accessor with its body, expanded in Fable.exe |
| engine/NTCScriptedControl_CActionTalkBase.h | FABLE_RETAIL_CACTIONTALKBASE_RESETLASTCAMERATAGINDEX | the static function and the two private statics that it resets |

- **Two rows need the setting of their copies' homes.** 0x006E7740 ends with `#pragma optimize("s", on)`: VC7.1 compiles the members of the timer map at the end of the file, and the copies that the link keeps (0x004DD287 0x004DB948 0x004DB91F 0x004DA2AC) come from units built for size. 0x008A03F0 and 0x008A0260 use the switch FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 that is in engine/CIntelligentPointer.h already.
- **0x008ABBA0 goes from strong to pick-any** (HOME_CHANGE.tsv). `CTCTargetingAI::SetScriptTargetOverride` is an inline function: tc_targeting_ai.hpp, line 23, by the line table of FableWin.pdb. Four rows outside the kit, 0x008C38B0, 0x008C3B50, 0x009547D0 and 0x00974110, use its body from engine/CTCTargetingAI.h and hold pick-any copies already; the kit's rows use the same body now. Fable.exe has it expanded in 0x00974110 and calls it twice.
- **The test in 0x0089DF10** reads +0x1D of CTCLight, the member Overridden. HEAD's row had called it m_on.

**Inline functions with a body in a shared header.** The line table of FableWin.pdb (coordinator/srclines.py) puts each of them in a header: `CTCDExperienceOrb::SetToDecayOverTime` tcd_experience_orb.hpp 25, `CTCGold::AddGold` tc_gold.hpp 18, `CTCLight::IsOverridden` tc_light.hpp 48, `CTCTargetingAI::StatGetClassTypeName` tc_targeting_ai.hpp 10, `CTCTargetingBase::SetScriptOverrideIgnoreEverything` tc_targeting_base.hpp 38, `CTCTavernTable::SetAvailableForUse` tc_tavern_table.hpp 59, `CActionTalkBase::ResetLastCameraTagIndex` tc_scripted_control.hpp 214.

**On top.** 0x008ABBA0 had a made-up name, `CClass_008abba0::AssignTarget_008abba0`. All three PDBs have `CTCTargetingAI::SetScriptTargetOverride(CThingCreatureBase*)`. Its two calls are 0x008A0364 in 0x008A0260 and 0x008A04B4 in 0x008A03F0; both rows are in the kit. descriptive_names.tsv has no line for it.

## Names

- **The 23 overrides,** by what was wrong with the symbol at HEAD:

| what was wrong | rows |
|---|---|
| public and not virtual (`QBE` in place of `UBE`), else right | 0x008985A0 0x00890710 0x0089D970 0x0089DC70 0x0089DD30 0x0089DF10 0x0089BCD0 0x0089BD90 0x008A1890 |
| a stand-in class (`CGameScriptInterfaceMethods` or `CGameScriptInterface_Methods`) | 0x0089F9E0 0x0089F910 0x0089FBB0 0x00896A30 0x00896E60 0x0089B110 0x008A03F0 |
| a free function | 0x0089E4C0 0x00890250 0x00891C80 0x0089DFF0 0x008913C0 |
| the right class and name, another type in the signature | 0x0089AC10 0x0088EA50 |

- **0x0088EA50** returns `ESex` and **0x0089AC10** takes `std::list<CCharString>&`; at HEAD they had `long` and a local list class. Both symbols stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
- **0x0089F9E0 and 0x0089F910** are the two `CreateEffect`: slot 100 with one position and a float, slot 101 with three positions.
- **Search.** Every name was searched in the raw bytes of the three PDB files. 27 rows stand in all three; 0x006E7150 and 0x006E7180 stand in FableWin.pdb and Ego_d.pdb. The deleting destructors count with their `??_E` form.
- **The old spellings.** None of the 24 has a second user: each stands in self_symbols.tsv for its own row or in none, and reloc_bindings.tsv has only 0x0089B110's own line.
- **ED1's planned callee names** are all used: `CTCDParticleEmitter::Create` 0x006E0970, `CTCCarrying::IsThingCarryingRangedWeapon` 0x006A1620, `CTCInventory::AddContextSensitivePreferredItem` 0x0058502D and `RemoveContextSensitivePreferredItem` 0x005829CD, `CTCCombat::AddThingToAlwaysBlock` 0x007352D0 and `RemoveThingToAlwaysBlock` 0x00734190, `CPlayer::HasMode` 0x00634160.
- **Two data names change in 0x0089B110,** both private in all three PDBs:

| address | now | at HEAD | proof in Fable.exe |
|---|---|---|---|
| 0x01380C34 | `long NTCScriptedControl::CActionTalkBase::DefaultCameraTagIndex` | `g_MovieCameraID` | -1 in the image; argument of `GetNextCameraTagIndex(long)` at 0x00716DA5; indexes DefaultCameraTags at 0x00716DAA to 0x00716DC0 |
| 0x013BAD00 | `ECameraLine NTCScriptedControl::CActionTalkBase::CameraLine` | `g_MovieState` | tested for 0, 1 and 2 at 0x00712EB0 |

- The class has no other static `long` and no other static enum. The row reaches both through `ResetLastCameraTagIndex()`, expanded at 0x0089B1EF.
- **Accessors that Ego_r.pdb does not have:** `AddGold`, `SetToDecayOverTime`, `SetAvailableForUse`, `SetScriptOverrideIgnoreEverything`, `IsOverridden`, `ResetLastCameraTagIndex` and CTCTargetingAI's `StatGetClassTypeName`. They are function symbols of FableWin.pdb and Ego_d.pdb.
- `g_pGameScriptInterfaceInstance` 0x0143E8F0 keeps its descriptive name.

## Tables

The class tables in the objects of the rows. "Slots" is the length in Fable.exe and in the object.

| table | class | slots | rows |
|---|---|---|---|
| 0x01238C8C | CScriptThing | 79 | 0x0089F9E0 0x0089F910 0x0089FBB0 0x006E7740 0x006E7D50 0x006E7150 0x006E7180 |
| 0x0123E7D8 | CIntelligentPointer<CThingCreatureBase> | 1 | 0x008A03F0 0x008ABBA0 0x008A0260 |
| 0x0126009C | CGameScriptInterfaceBase | 917 | 0x006E7740 0x006E7D50 0x006E7150 0x006E7180 |
| 0x01260F0C | CGameScriptInterface | 918 | 0x006E7740 0x006E7D50 0x006E7150 0x006E7180 |

## Tests

- All tests are as at HEAD; the kit has no test file. The 29 test files model their functions themselves, none includes the row's source.

## Proof

- **Bytes.** All 29 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 10 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** One home, 0x008ABBA0, goes from strong to pick-any. It stands in HOME_CHANGE.tsv and on the MAY list of home_change.py. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 29 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 11898 rows include one of the 13 changed headers (counted on FullDecomp-C 6f073f6818): 8 rows of the kit and 11890 outside it. In none of those outside does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Call targets (step 4c).** 129 references to landed or bound functions and data, 0 to a wrong address or value, 0 to a home with another name.
- **Things (ROWDATA).** 29 rows read, 4 things compared, 0 rows differ, 0 not read.
- **Local models.** local_models.py: 29 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 30 addresses that got a name: 28 end as agree_pdb. The two others are the statics 0x01380C34 and 0x013BAD00. They go from split_unknown to split_fixable, because 0x0089B110 uses the PDB names now and 0x00712E40 and 0x00716B30 still use others (see "Open work").

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): one name, `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` 0x0040F020. The PDBs' signature returns the iterator class of their STL; in STLport 4.6 the iterator of a vector is a pointer. The spelling is the landed one.

**LEFT.tsv.** No line: the build proved all 29 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- **0x00712E40, 0x00716B30 and 0x00716DE0** still use other spellings for the two statics (`CurrentCameraTagIndex`, `ConversationCameraSide`, `g_ConversationCameraSide`). No PDB has these names. Until the three rows change, each of the two addresses has more than one name. The right names went to account D.
- **One body for GetTCOfLeafType.** Nine rows still use the older form under FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE. Each was compiled with the new switch. Eight stay equal: 0x004AC030, 0x00518DC0, 0x005FE840, 0x0064DD9A, 0x0068DD00, 0x007032F0, 0x00802E00 and 0x0082AFA0; six of them, all but 0x004AC030 and 0x0064DD9A, also lose their differing copy of 0x005943A2. In 0x0064DD9A the copy of 0x00518DC0 that it uses differs from its home at HEAD, and the new form changes it to another one that differs. Only 0x004A3740 (CWorld::UpdateRegionLoad) differs then, 8908 bytes for 8948. They are not in this kit. When that row is cured, the older form can go.

**Gate.** The full gate passed on FullDecomp-C b2856218c7; stage sha aa3552352d4f8f65a127d25e265a98df4a1be599.

## Landing

- Queue subject: land: CGameScriptInterface's class tables, constructor and 23 script calls under their right names, 29 rows
- Body: 29 rows. The 918 slots of CGameScriptInterface and the 917 of its base now all name the right function; 23 of them had a home under another name. The rows stand on the shared classes, 173 local class definitions are gone.
