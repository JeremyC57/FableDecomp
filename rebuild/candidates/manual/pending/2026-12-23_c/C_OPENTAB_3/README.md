# C_OPENTAB_3: fourteen thing components from the shared headers

Account C link-first kit, 114 rows, all edited. Part three; C_OPENTAB_1 and C_OPENTAB_2 are the parts before it.

**Two families in one kit.** They share no file, no header and no row, and neither calls a row of the other. Family A has 68 rows in ten components, family B 46: 43 in four components and three rows that call `CTCEmoteIcon::SetEmoteText` ("The three callers"). The one contact: three files of family B include stlport/fable_containers.h, which family A edits with an opt-in that is off for them.

**Claims.** The claim lines name family B's rows and headers under C_OPENTAB_4. That name is not used for a kit.

**Order.** stlport/fable_containers.h stands on the text of C_OPENTAB_2.

## What was wrong

- The rows declared their classes in the file, 232 class definitions in all: 104 in family A, 128 in family B (counted in the sources of HEAD, nested ones included). The class tables in the objects had only the slots that a row needed.
- 21 rows had a name that is not the function's: see "Names".

## What to read

- **26 rows have a body of more than one line, or helper text:** 0x004DAEE9 0x004DB3DB 0x004DE6B6 0x004E3325 0x00702AA0 0x00702AC0 0x00702B10 0x00714F60 0x00717450 0x0071AA50 0x0071AB10 0x0071AC20 0x0071AC70 0x0071AE90 0x0071AF30 0x0071AFE0 0x0071B040 0x007F8860 0x007F8B50 0x007F8B60 0x007FFD60 0x0080F130 0x0080F210 0x0080FD30 0x0080FD90 0x00864580
- 54 rows are one function with a body of one line on the shared class.
- 2 rows have no body of their own, only the instance of an STLport template: 0x004AB470 0x007F8760
- 32 rows are thin: they include another row's file (table below).

## What changes

- **Shared classes.** No row declares a class that has a shared header. One class is still declared in the row, in 0x00714F60 and 0x00717450: CActionOverheadTalkToThing, which has none; it stands on the shared CActionTalkBase now. All 17 class tables in the objects have the length of Fable.exe and the right function in every slot (tabchk.py; the list is under "Tables").
- **Family A, ten components:** CTCActionUseReadable, CTCVillageMember, CTCDiceGame, CTCPlot, CTCCreatureItemLevitationBase, CTCCreatureItemLevitationHero, CTCSingleUserActionPoints, CTCNamedUserActionPoints, CTCGatherPointBuilding and CTCGatherPointRadialArea.
- **Family B, four components:** CTCParticleAttacher, CTCNymph, CTCDayOrNightOnlySupport and CTCEmoteIcon.
- Constructor, factory, class name, interface type and the small overrides stand as members of the class. The destructors are the compiler's own by the class records of Ego_r.pdb and FableWin.pdb, so none is declared.
- **Six headers are new.**
  - Family A: engine/CTCCreatureItemLevitationHero.h, CTCDiceGame.h, CTCGatherPointBuilding.h, CTCGatherPointRadialArea.h and CTCPlot.h. Base and class table come from the RTTI of Fable.exe, members and access from Ego_r.pdb and FableWin.pdb.
  - Family B: engine/CKillParticle.h, the function object that CTCParticleAttacher gives to `for_each`.
- **These headers get opt-ins,** all off by default:

| family | header | opt-in | what it adds |
|---|---|---|---|
| A | engine/CTCActionUseReadable.h | FABLE_RETAIL_CTCACTIONUSEREADABLE_LIFETIME | constructor, factory, class name and the other overrides. It stops with an error beside the two PASS27 switches, which have their own constructor |
| A | engine/CTCCreatureItemLevitationBase.h | FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS | constructor and the other overrides |
| A | engine/CTCNamedUserActionPoints.h | FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS_FACTORY | factory and class name |
| A | engine/CTCUserActionPointBase.h | FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_FACTORY | factory and class name of CTCSingleUserActionPoints |
| A | engine/CTCVillageMember.h | FABLE_RETAIL_CTCVILLAGEMEMBER_LIFETIME | constructor and class name |
| A | stlport/fable_containers.h | FABLE_RETAIL_STLP_LIST_ALLOC_CTOR_FORCEINLINE | list(alloc) with the same body, forced inline: 0x004DE6B6, 0x004DE6ED and 0x004E0968 call `_List_base(alloc)` 0x004AB470 in place of it |
| B | engine/CTCParticleAttacher.h | FABLE_RETAIL_CTCPARTICLEATTACHER_LIFETIME | constructor, factory, class name and the other overrides |
| B | engine/CTCNymph.h | FABLE_RETAIL_CTCNYMPH_LIFETIME | constructor, factory, class name and the other overrides |
| B | engine/CTCDayOrNightOnlySupport.h | FABLE_RETAIL_CTCDAYORNIGHTONLYSUPPORT_LIFETIME | constructor, factory, class name and the other overrides |
| B | engine/CTCEmoteIcon.h | FABLE_RETAIL_CTCEMOTEICON_LIFETIME | constructor, factory, class name and the other overrides; the written destructor, copy constructor and assignment are left out, they are the compiler's own |
| B | engine/CCardinalSpline.h | FABLE_RETAIL_CCARDINALSPLINE_SETCONTROLPOINTSIZE | `SetControlPointSize`, expanded in 0x0080FD90 |
| B | engine/CQuestManager.h | FABLE_RETAIL_CQUESTMANAGER_DAYORNIGHTONLYSTRING | the string that CTCDayOrNightOnlySupport asks for |

- **The three callers.** 0x00714F60, 0x00717450 and 0x00864580 call `SetEmoteText` and named its first parameter `long` or an enum of their own. They came in because the renamed 0x0071AC70 would have left their calls on the old names.
  - 0x00714F60 and 0x00717450 (`CActionOverheadTalkToThing::DisplayText` and `Update`) stand on the shared CActionTalkBase, CThing, CMainGameComponent and CTCEmoteIcon; the statements are those of HEAD. The priority 7 is `EMOTE_PRIORITY_DEBUG_LOW` of the shared enum.
  - Both used a getter of their own for the text of the current message. It is `CActionTalkBase::GetText` of the shared header: expanded in 0x00714F60, called four times in 0x00717450. The copy in 0x00717450's object equals its home 0x00713290, whose own name is open work.
  - 0x00864580 (`NCreatureAI::StopSpeaking`) stands on engine/CThingCreatureBase.h, CTCEmoteIcon.h and NCreatureAI.h.
- **One file for a class.** The thin rows include the file that makes VC7.1 write their function:

| file | thin rows |
|---|---|
| 0x004DA9D7 `CTCActionUseReadable::CTCActionUseReadable(CThing&)` | 0x004DC021 0x004DC03D |
| 0x004DA9FB `CTCActionUseReadable::GetClassTypeName() const` | 0x004D2B8D |
| 0x004DAEE9 `CTCVillageMember::CTCVillageMember(CThing&)` | 0x004DC63D 0x004DC659 |
| 0x004DAF1B `CTCVillageMember::GetClassTypeName() const` | 0x004D31D8 |
| 0x004DB3DB `CTCDiceGame::CTCDiceGame(CThing&)` | 0x004D607C 0x004DB417 |
| 0x004DB407 `CTCDiceGame::GetClassTypeName() const` | 0x004D6069 |
| 0x004DB433 `CTCPlot::CTCPlot(CThing&)` | 0x004DB461 |
| 0x004DB451 `CTCPlot::GetClassTypeName() const` | 0x004D608F |
| 0x004DE6B6 `CTCCreatureItemLevitationBase::CTCCreatureItemLevitationBase(CThing&)` | 0x004DE6ED 0x004E0968 |
| 0x004DE742 `CTCCreatureItemLevitationHero::CTCCreatureItemLevitationHero(CThing&)` | 0x004E09E4 |
| 0x004DE75A `CTCCreatureItemLevitationHero::GetClassTypeName() const` | 0x004D45A1 |
| 0x004DE7FD `CTCParticleAttacher::CTCParticleAttacher(CThing&)` | 0x004E0BDA 0x004E0BF6 |
| 0x004DE829 `CTCParticleAttacher::GetClassTypeName() const` | 0x004D4A43 |
| 0x004E0350 `CTCSingleUserActionPoints::CTCSingleUserActionPoints(CThing&)` | 0x004E037C |
| 0x004E036C `CTCSingleUserActionPoints::GetClassTypeName() const` | 0x004D34DA |
| 0x004E0398 `CTCNamedUserActionPoints::CTCNamedUserActionPoints(CThing&)` | 0x004E241C |
| 0x004E03BF `CTCNamedUserActionPoints::GetClassTypeName() const` | 0x004D34ED |
| 0x004E0AFB `CTCGatherPointBuilding::CTCGatherPointBuilding(CThing&)` | 0x004E290E |
| 0x004E0B13 `CTCGatherPointBuilding::GetClassTypeName() const` | 0x004D4901 |
| 0x004E0B23 `CTCGatherPointRadialArea::CTCGatherPointRadialArea(CThing&)` | 0x004E2947 |
| 0x004E0B3B `CTCGatherPointRadialArea::GetClassTypeName() const` | 0x004D4914 |
| 0x004E3325 `CTCNymph::CTCNymph(CThing&)` | 0x004E339F 0x004E33BB |
| 0x004E338C `CTCNymph::GetClassTypeName() const` | 0x004D617B |
| 0x00702AA0 `CTCDayOrNightOnlySupport::CTCDayOrNightOnlySupport(CThing&)` | 0x00702BF0 |
| 0x0071AFE0 `CTCEmoteIcon::CTCEmoteIcon(CThing&)` | 0x0071B100 0x0071B120 |

- **Selection.** No function that is written in a source file changes its selection, so the kit has no HOME_CHANGE.tsv. The 14 deleting destructors become pick-any by the language's rule.
- **Scaffolding, family A.** `DestroyDiceGame` in 0x004DB3DB and `DestroyLevitation` in 0x004DE6B6 are never called and are marked "Fidelity: scaffolding, not retail". Each is a second use of the destructor and keeps VC7.1 from expanding it in the deleting destructor.
- **Scaffolding, family B.** 0x004E3325 has helper text marked "Fidelity: scaffolding, not retail": explicit specialisations with the bodies of the shared headers. VC7.1 compiles a member of a class template with the setting at the end of the file, and the copies in this object have two: `CIntelligentPointer<CThing>`'s deleting destructor 0x004A9710 is compiled for speed, `CIntelligentPointer<CThingCreatureBase>`'s 0x004D6915 and the two of `CDefPointer<const CNymphDef>` (0x004D6B90, 0x004D9B27) for size.

**On top.** Nothing was changed beside the task. The existing header texts get opt-ins only. Two old lines differ: the size check in engine/CTCParticleAttacher.h is pinned to its old line number, and in engine/CTCEmoteIcon.h the condition around the written destructor also asks for the new opt-in to be off.

## Names

- **13 names change in family A:**

| rows | now | at HEAD |
|---|---|---|
| 0x004DB417 0x004DB461 0x004DC021 0x004DC63D 0x004E037C 0x004E0968 0x004E09E4 0x004E241C 0x004E290E 0x004E2947 | the deleting destructor of the class | a free function |
| 0x007FFD60 | `CTCGatherPointRadialArea::IsPointInside(const C3DVector&) const` | `vfunc_28` |
| 0x007FFE80 | `CTCGatherPointRadialArea::OnSerialiseLeaf(CPersistContext&)` | `vfunc_1` |
| 0x004AB470 | `std::_List_base<CThing*>::_List_base(const allocator<CThing*>&)` | `ListNode_AllocateSelfLinked` |

- **Eight names change in family B:**

| rows | now | at HEAD |
|---|---|---|
| 0x004E0BDA 0x004E339F 0x00702BF0 0x0071B100 | the deleting destructor of the class | a free function or `ScalarDeletingDestructor` |
| 0x004D3C61 | `static CTCBase* CTCEmoteIcon::Alloc(CThing&)` | the free function `CTCEmoteIcon_Alloc` |
| 0x0071AFE0 | `CTCEmoteIcon::CTCEmoteIcon(CThing&)`, private | public, with a `CThing*` |
| 0x0071AC70 | `CTCEmoteIcon::SetEmoteText(EEmotePriority, const CWideString&, float, float)` | a `long` for the priority |
| 0x007F8760 | `std::for_each<CIntelligentPointer<CThing>*, CKillParticle>` | the same with `SKillThing` |

- **The deleting destructors in the class tables.** The homes of all 14 are rows of this kit, and all 14 get the right name (vtgate2.py reads slot 0 of each of these tables as OK, with equal bytes).
- **0x004AB470 is a best guess** and has a descriptive line.
  - Its one call is at 0x004DE6D1 in the constructor 0x004DE6B6, whose member LevitatingItems is a std::list<CThing*> by Ego_r.pdb.
  - `list(alloc)` 0x004AC030 has the same 32 bytes under its own name, with its own calls at 0x004A4915 and 0x004A53F7. The linker keeps one copy of each symbol, so a second function with the same bytes has another name. In STLport 4.6 that is the constructor of the list's base. Another element type is ruled out for that call.
  - ED1 had planned `??0CLevitatedItemList@@QAE@ABUSAllocator@@@Z`. Neither Ego_r.pdb, FableWin.pdb nor Ego_d.pdb holds the text CLevitatedItemList, so the name was not taken.
- **`CKillParticle`, not `SKillThing`.** The text SKillThing stands in none of the three PDB files; CKillParticle stands 27 times in FableWin.pdb and Ego_d.pdb together. Two more rows used the wrong name, 0x007F8860 and 0x007F8B60; both are in the kit, and none is left after it.
- **0x007F8760 is a best guess** and has a descriptive line: no PDB lists this instance of STLport 4.6. FableWin.pdb and Ego_d.pdb list `for_each` with the same function object over their own vector iterator. Its calls are at 0x007F8877, 0x007F8B2A and 0x007F8B84, all in CTCParticleAttacher.
- **ED1's plans** for three rows of this kit:
  - 0x004D3C61: `?Alloc@CTCEmoteIcon@@SIPAVCTCBase@@AAVCThing@@@Z`. The row has that name now.
  - 0x0071AA50: the call of 0x00415FC1 is `CMainGameComponent::ConvertSecondsToWF` instead of `SecondsToFrames`. The row calls it by that name now, which is also the name of its home.
  - 0x004DE7FD: no plan.
- **Search.** Every name was searched in the raw bytes of the three PDB files; the head of each row names the files that have its name.
  - Family A: 52 rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; 15 stand in FableWin.pdb and Ego_d.pdb (0x004D2B8D 0x004D31D8 0x004D34DA 0x004D34ED 0x004D45A1 0x004D4901 0x004D4914 0x004D6069 0x004D607C 0x004D608F 0x004DB433 0x004DE742 0x004E0350 0x004E0AFB 0x004E0B23); 0x004AB470 stands in none.
  - Family B: 43 rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; two stand in FableWin.pdb and Ego_d.pdb (0x004D4A43, 0x004D617B); 0x007F8760 stands in none.

## Tables

The class tables in the objects of the rows. "Slots" is the length in Fable.exe and in the object. The table goes with the class name through its RTTI.

| table | class | slots | rows |
|---|---|---|---|
| 0x0122F598 | CEnginePrimitiveHandle | 1 | 0x0071AFE0 0x0071B100 0x0071B120 |
| 0x01238C6C | CIntelligentPointer<CThing> | 1 | 0x004E3325 0x004E339F 0x004E33BB |
| 0x0123E7D8 | CIntelligentPointer<CThingCreatureBase> | 1 | 0x004E3325 0x004E339F 0x004E33BB |
| 0x0123F234 | CTCActionUseReadable | 32 | 0x004DA9D7 0x004DC021 0x004DC03D |
| 0x0124007C | CTCVillageMember | 28 | 0x004DAEE9 0x004DC63D 0x004DC659 |
| 0x0124093C | CTCDiceGame | 28 | 0x004D607C 0x004DB3DB 0x004DB417 |
| 0x012409B4 | CTCPlot | 28 | 0x004DB433 0x004DB461 |
| 0x0124156C | CTCCreatureItemLevitationBase | 32 | 0x004DE6B6 0x004DE6ED 0x004E0968 |
| 0x0124167C | CTCCreatureItemLevitationHero | 32 | 0x004DE742 0x004E09E4 |
| 0x0124176C | CTCParticleAttacher | 28 | 0x004DE7FD 0x004E0BDA 0x004E0BF6 |
| 0x01241EAC | CTCSingleUserActionPoints | 29 | 0x004E0350 0x004E037C |
| 0x01241F24 | CTCNamedUserActionPoints | 29 | 0x004E0398 0x004E241C |
| 0x01242264 | CTCGatherPointBuilding | 31 | 0x004E0AFB 0x004E290E |
| 0x012422E4 | CTCGatherPointRadialArea | 31 | 0x004E0B23 0x004E2947 |
| 0x01242AD4 | CTCNymph | 28 | 0x004E3325 0x004E339F 0x004E33BB |
| 0x01264D3C | CTCDayOrNightOnlySupport | 28 | 0x00702AA0 0x00702BF0 |
| 0x01265ABC | CTCEmoteIcon | 28 | 0x0071AFE0 0x0071B100 0x0071B120 |

## Tests

- **12 tests change.** Each links the row's object, and each fails with wrong objects in place of it (the controls; compiled and run for every one of the 12).
  - 11 class names: 0x004DA9FB 0x004DAF1B 0x004DB407 0x004DB451 0x004DE75A 0x004DE829 0x004E036C 0x004E03BF 0x004E0B13 0x004E0B3B 0x004E338C. The object holds the inline StatGetClassTypeName now, so the test no longer defines it. It defines the string constructor and asks for one call, on the caller's result, with the name and the length -1 (HEAD asked for no length). Controls: another text, length 0, two calls.
  - 0x004DE6ED: the object holds the class table, so the test defines the functions that the table names. It asks what HEAD's test asks (the list at +0x0C first, then the base, each once) and that nothing else runs and the words behind the list stay. Controls: no list, the list twice, the list at a wrong place, a changed count.
- The other tests are as at HEAD.

## Proof

- **Bytes.** All 114 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 35 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 15 homes, 0x004AB470, 0x004DB417, 0x004DB461, 0x004DC021, 0x004DC63D, 0x004E037C, 0x004E0968, 0x004E09E4, 0x004E0BDA, 0x004E241C, 0x004E290E, 0x004E2947, 0x004E339F, 0x00702BF0, 0x0071B100, go from strong to pick-any. 14 of them are deleting destructors (0x004DB417 0x004DB461 0x004DC021 0x004DC63D 0x004E037C 0x004E0968 0x004E09E4 0x004E0BDA 0x004E241C 0x004E290E 0x004E2947 0x004E339F 0x00702BF0 0x0071B100), which VC7.1 always makes pick-any. 0x004AB470 is a member of a class template: the language rule makes it pick-any. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 114 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 34282 landed rows outside the kit include one of the 12 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Call targets (step 4c).** 238 references to landed or bound functions, 0 to a wrong address or value. Four go to a function whose own row still has a wrong name: 0x00717450 calls 0x00713290 as `CActionTalkBase::GetText` (see "Open work").
- **Things (ROWDATA).** 114 rows read, 22 things compared, 0 rows differ, 0 not read.
- **Local models.** local_models.py: 114 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 24 addresses that got a name: 20 end as agree_pdb, 2 end as agree_descriptive, 1 end as agree_std, 1 end as split_fixable.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): Two names, both members of std::vector whose signature depends on the STL. 0x004AC0F0 `erase` takes and returns plain pointers in STLport 4.6; the PDB builds use another STL with iterator classes. 0x0075C040 is `resize(n, value)`; Ego_r.pdb and FableWin.pdb have only `resize(n)` for vector<C3DVector>.

**Binding lines without a user after this kit.** Three lines of reloc_bindings.tsv (numbers at 1dac7cf42d): 4935 `?SetEmoteText@CTCEmoteIcon@@QAEXJABVCWideString@@MM@Z` and 5508 `?SetEmoteText@CTCEmoteIcon@@QAEXW4EEmotePriority@@ABVCWideString@@MM@Z`, both to 0x0071AC70, and 9098 `?GetCurrentMessageText@CActionTalkBase@NTCScriptedControl@@QAE?AVCWideString@@XZ` to 0x00713290. Their last users were 0x00714F60, 0x00717450 and 0x00864580. The kit does not edit the oracle.

**LEFT.tsv.** No line: the build proved all 114 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- 0x0071AB20 of CTCEmoteIcon keeps its own classes: it needs another spelling of the squared length in engine/C3DVector.h.
- CTCInGameMenu and CTCQuestCompletionUI are not in this kit. Their destructors are written functions.
- **Old names in rows outside the kit.** 0x00B18110 and 0x00B18390 call 0x0075C040 as `CVector3D::resize`. Their binding stays valid; they get the right name when they are rows of a kit.
- **0x00713290** is `NTCScriptedControl::CActionTalkBase::GetText() const` by all three PDBs and still lands as the free function `CCategory_GetHighlightedItemCountInCategory`. It was written in tc_scripted_control.cpp, not in the class: the line table of FableWin.pdb gives lines 1415 to 1417 of that file (coordinator/srclines.py). The shared header has it in the class. The cure is one unit with GetText written out of line, holding 0x007132C0, 0x00713290, 0x00714F60 and 0x00717450; that is a later kit, C_TALKBASE_1.
- **CActionOverheadTalkToThing** has no shared header; its constructor 0x00717BC0 is not in this kit.
- **0x007F8890** (CTCNymph) calls 0x007F8760 too, at 0x007F8B2A. It is not in this kit.

**Gate.** The full gate passed on FullDecomp-C 86e215d765; stage sha fd2c77f18dcea9c6a2b938256bcf1d32ad84c4fe.

## Landing

- Queue subject: land: fourteen thing components from the shared headers, 114 rows
- Body: 114 rows. 230 local class definitions are gone. Constructors, factories, class names, small overrides and destructors of fourteen components stand on their shared classes, with the class tables of Fable.exe. 21 functions get their right names, and the three callers of CTCEmoteIcon::SetEmoteText call it by its own.
