# C_OPENTAB_3: fourteen thing components from the shared headers

Account C link-first kit, @@NALL@@ rows, all edited. Part three; C_OPENTAB_1 and C_OPENTAB_2 are the parts before it.

**Two families in one kit.** They share no file, no header and no row, and neither calls a row of the other. Family A has 68 rows in ten components, family B 43 rows in four. The one contact: three files of family B include stlport/fable_containers.h, which family A edits with an opt-in that is off for them.

**Claims.** The claim lines name family B's rows and headers under C_OPENTAB_4. That name is not used for a kit.

**Order.** stlport/fable_containers.h stands on the text of C_OPENTAB_2.

## What was wrong

- The rows declared their classes in the file, 214 class definitions in all: 104 in family A, 110 in family B (counted in the sources of HEAD, nested ones included). The class tables in the objects had only the slots that a row needed.
- 21 rows had a name that is not the function's: see "Names".

## What to read

- **23 rows have a body of more than one line, or helper text:** 0x004DAEE9 0x004DB3DB 0x004DE6B6 0x004E3325 0x00702AA0 0x00702AC0 0x00702B10 0x0071AA50 0x0071AB10 0x0071AC20 0x0071AC70 0x0071AE90 0x0071AF30 0x0071AFE0 0x0071B040 0x007F8860 0x007F8B50 0x007F8B60 0x007FFD60 0x0080F130 0x0080F210 0x0080FD30 0x0080FD90
- 54 rows are one function with a body of one line on the shared class.
- 2 rows have no body of their own, only the instance of an STLport template: 0x004AB470 0x007F8760
- 32 rows are thin: they include another row's file (table below).

## What changes

- **Shared classes.** No row declares a class of its own any more. All 17 class tables in the objects have the length of Fable.exe and the right function in every slot (tabchk.py; the list is under "Tables").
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

- **No written function changes its selection,** so the kit has no HOME_CHANGE.tsv. The 14 deleting destructors become pick-any by the language's rule.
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
  - Family B: 40 rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; two stand in FableWin.pdb and Ego_d.pdb (0x004D4A43, 0x004D617B); 0x007F8760 stands in none.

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

- All tests are as at HEAD; the kit has no test file.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers (--headers).** @@INCL@@
- **Call targets (step 4c).** @@CALLS@@
- **Things (ROWDATA).** @@ROWDATA@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIG@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Open work

- 0x0071AB20 of CTCEmoteIcon keeps its own classes: it needs another spelling of the squared length in engine/C3DVector.h.
- CTCInGameMenu and CTCQuestCompletionUI are not in this kit. Their destructors are written functions.
- **Old names in rows outside the kit.** Their bindings stay valid; they get the right name when they are rows of a kit: 0x00714F60 and 0x00717450 call 0x0071AC70 with a `long` for the priority, 0x00864580 (`NCreatureAI::StopSpeaking`) calls it with a local enum outside the class (`W4EEmotePriority@@`, a binding line of its own); 0x00B18110 and 0x00B18390 call 0x0075C040 as `CVector3D::resize`.
- **0x007F8890** (CTCNymph) calls 0x007F8760 too, at 0x007F8B2A. It is not in this kit.

## Landing

- Queue subject: land: fourteen thing components from the shared headers, @@NALL@@ rows
- Body: @@NALL@@ rows. 214 local class definitions are gone. Constructors, factories, class names, small overrides and destructors of fourteen components stand on their shared classes, with the class tables of Fable.exe. 21 functions get their right names.
