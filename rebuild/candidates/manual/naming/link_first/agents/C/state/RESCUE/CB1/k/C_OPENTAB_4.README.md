# C_OPENTAB_4: particle attacher, nymph, day-or-night support and emote icon from the shared headers

Account C link-first kit, @@NALL@@ rows, all edited. Part four of the open class tables, after C_OPENTAB_3.

## What was wrong

- The rows declared their classes in the file, 110 class definitions in all (counted in the sources of HEAD, nested ones included). The class tables in the objects had only the slots that a row needed.
- Eight rows had a name that is not the function's: see "Names".

## What changes

- **Shared classes.** No row declares a class of its own any more. All 7 class tables in the objects have the length of Fable.exe and the right function in every slot (tabchk.py; the list is under "Tables").
- **Four components:** CTCParticleAttacher, CTCNymph, CTCDayOrNightOnlySupport and CTCEmoteIcon. Constructor, factory, class name, interface type and the small overrides stand as members of the class. The destructors are the compiler's own by the class records of Ego_r.pdb and FableWin.pdb, so none is declared.
- **One header is new:** engine/CKillParticle.h, the function object that CTCParticleAttacher gives to `for_each`.
- **These headers get opt-ins,** all off by default:

| header | opt-in | what it adds |
|---|---|---|
| engine/CTCParticleAttacher.h | FABLE_RETAIL_CTCPARTICLEATTACHER_LIFETIME | constructor, factory, class name and the other overrides |
| engine/CTCNymph.h | FABLE_RETAIL_CTCNYMPH_LIFETIME | constructor, factory, class name and the other overrides |
| engine/CTCDayOrNightOnlySupport.h | FABLE_RETAIL_CTCDAYORNIGHTONLYSUPPORT_LIFETIME | constructor, factory, class name and the other overrides |
| engine/CTCEmoteIcon.h | FABLE_RETAIL_CTCEMOTEICON_LIFETIME | constructor, factory, class name and the other overrides; the written destructor, copy constructor and assignment are left out, they are the compiler's own |
| engine/CCardinalSpline.h | FABLE_RETAIL_CCARDINALSPLINE_SETCONTROLPOINTSIZE | `SetControlPointSize`, expanded in 0x0080FD90 |
| engine/CQuestManager.h | FABLE_RETAIL_CQUESTMANAGER_DAYORNIGHTONLYSTRING | the string that CTCDayOrNightOnlySupport asks for |

- **One file for a class.** 9 rows include the file that makes VC7.1 write their function:

| file | thin rows |
|---|---|
| 0x004DE7FD `CTCParticleAttacher::CTCParticleAttacher(CThing&)` | 0x004E0BDA 0x004E0BF6 |
| 0x004DE829 `CTCParticleAttacher::GetClassTypeName() const` | 0x004D4A43 |
| 0x004E3325 `CTCNymph::CTCNymph(CThing&)` | 0x004E339F 0x004E33BB |
| 0x004E338C `CTCNymph::GetClassTypeName() const` | 0x004D617B |
| 0x00702AA0 `CTCDayOrNightOnlySupport::CTCDayOrNightOnlySupport(CThing&)` | 0x00702BF0 |
| 0x0071AFE0 `CTCEmoteIcon::CTCEmoteIcon(CThing&)` | 0x0071B100 0x0071B120 |

- **No written function changes its selection,** so the kit has no HOME_CHANGE.tsv. The four deleting destructors become pick-any by the language's rule.
- **Scaffolding.** 0x004E3325 has helper text marked "Fidelity: scaffolding, not retail": explicit specialisations with the bodies of the shared headers. VC7.1 compiles a member of a class template with the setting at the end of the file, and the copies in this object have two: `CIntelligentPointer<CThing>`'s deleting destructor 0x004A9710 is compiled for speed, `CIntelligentPointer<CThingCreatureBase>`'s 0x004D6915 and the two of `CDefPointer<const CNymphDef>` (0x004D6B90, 0x004D9B27) for size.

## Names

- **Eight names change:**

| rows | now | at HEAD |
|---|---|---|
| 0x004E0BDA 0x004E339F 0x00702BF0 0x0071B100 | the deleting destructor of the class | a free function or `ScalarDeletingDestructor` |
| 0x004D3C61 | `static CTCBase* CTCEmoteIcon::Alloc(CThing&)` | the free function `CTCEmoteIcon_Alloc` |
| 0x0071AFE0 | `CTCEmoteIcon::CTCEmoteIcon(CThing&)`, private | public, with a `CThing*` |
| 0x0071AC70 | `CTCEmoteIcon::SetEmoteText(EEmotePriority, const CWideString&, float, float)` | a `long` for the priority |
| 0x007F8760 | `std::for_each<CIntelligentPointer<CThing>*, CKillParticle>` | the same with `SKillThing` |

- **`CKillParticle`, not `SKillThing`.** The text SKillThing stands in none of the three PDB files; CKillParticle stands 27 times in FableWin.pdb and Ego_d.pdb together. Two more rows used the wrong name, 0x007F8860 and 0x007F8B60; both are in the kit, and none is left after it.
- **0x007F8760 is a best guess** and has a descriptive line: no PDB lists this instance of STLport 4.6. FableWin.pdb and Ego_d.pdb list `for_each` with the same function object over their own vector iterator. Its calls are at 0x007F8877, 0x007F8B2A and 0x007F8B84, all in CTCParticleAttacher.
- **The deleting destructors in the class tables.** The homes of all four are rows of this kit, and all four get the right name (HOME_NAME lines of vtgate2.py).
- **ED1's plans** for three rows of this kit:
  - 0x004D3C61: `?Alloc@CTCEmoteIcon@@SIPAVCTCBase@@AAVCThing@@@Z`. The row has that name now.
  - 0x0071AA50: the call of 0x00415FC1 is `CMainGameComponent::ConvertSecondsToWF` instead of `SecondsToFrames`. The row calls it by that name now, which is also the name of its home.
  - 0x004DE7FD: no plan.
- **Search.** Every name was searched in the raw bytes of the three PDB files. 40 rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; two stand in FableWin.pdb and Ego_d.pdb (0x004D4A43, 0x004D617B); 0x007F8760 stands in none. The head of each row names the files that have its name.

## Tables

The class tables in the objects of the rows. "Slots" is the length in Fable.exe and in the object. The table goes with the class name through its RTTI.

| table | class | slots | rows |
|---|---|---|---|
| 0x0122F598 | CEnginePrimitiveHandle | 1 | 0x0071AFE0 0x0071B100 0x0071B120 |
| 0x01238C6C | CIntelligentPointer<CThing> | 1 | 0x004E3325 0x004E339F 0x004E33BB |
| 0x0123E7D8 | CIntelligentPointer<CThingCreatureBase> | 1 | 0x004E3325 0x004E339F 0x004E33BB |
| 0x0124176C | CTCParticleAttacher | 28 | 0x004DE7FD 0x004E0BDA 0x004E0BF6 |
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

## Landing

- Queue subject: land: particle attacher, nymph, day-or-night support and emote icon from the shared headers, @@NALL@@ rows
- Body: @@NALL@@ rows. 110 local class definitions are gone. Constructors, factories, class names, overrides and destructors of four components stand on their shared classes, with the class tables of Fable.exe. Eight functions get their right names.
