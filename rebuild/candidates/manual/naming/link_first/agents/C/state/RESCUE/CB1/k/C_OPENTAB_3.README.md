# C_OPENTAB_3: ten thing components from the shared headers

Account C link-first kit, @@NALL@@ rows, all edited. Part three; C_OPENTAB_1 and C_OPENTAB_2 are the parts before it.

**Order.** stlport/fable_containers.h stands on the text of C_OPENTAB_2.

## What was wrong

- The rows declared their classes in the file, 104 class definitions in all (counted in the sources of HEAD, nested ones included). The class tables in the objects had only the slots that a row needed.
- 13 rows had a name that is not the function's: see "Names".

## What changes

- **Shared classes.** No row declares a class of its own any more. All 10 class tables in the objects have the length of Fable.exe and the right function in every slot (tabchk.py; the list is under "Tables").
- **Ten components:** CTCActionUseReadable, CTCVillageMember, CTCDiceGame, CTCPlot, CTCCreatureItemLevitationBase, CTCCreatureItemLevitationHero, CTCSingleUserActionPoints, CTCNamedUserActionPoints, CTCGatherPointBuilding and CTCGatherPointRadialArea. Constructor, factory, class name, interface type and the small overrides stand as members of the class. The destructors are the compiler's own by the class records of Ego_r.pdb and FableWin.pdb, so none is declared.
- **Five headers are new:** engine/CTCCreatureItemLevitationHero.h, CTCDiceGame.h, CTCGatherPointBuilding.h, CTCGatherPointRadialArea.h and CTCPlot.h. Base and class table come from the RTTI of Fable.exe, members and access from Ego_r.pdb and FableWin.pdb.
- **These headers get opt-ins,** all off by default:

| header | opt-in | what it adds |
|---|---|---|
| engine/CTCActionUseReadable.h | FABLE_RETAIL_CTCACTIONUSEREADABLE_LIFETIME | constructor, factory, class name and the other overrides. It stops with an error beside the two PASS27 switches, which have their own constructor |
| engine/CTCCreatureItemLevitationBase.h | FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS | constructor and the other overrides |
| engine/CTCNamedUserActionPoints.h | FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS_FACTORY | factory and class name |
| engine/CTCUserActionPointBase.h | FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_FACTORY | factory and class name of CTCSingleUserActionPoints |
| engine/CTCVillageMember.h | FABLE_RETAIL_CTCVILLAGEMEMBER_LIFETIME | constructor and class name |
| stlport/fable_containers.h | FABLE_RETAIL_STLP_LIST_ALLOC_CTOR_FORCEINLINE | list(alloc) with the same body, forced inline: 0x004DE6B6, 0x004DE6ED and 0x004E0968 call `_List_base(alloc)` 0x004AB470 in place of it |

- **One file for a class.** 23 rows include the file that makes VC7.1 write their function:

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
| 0x004E0350 `CTCSingleUserActionPoints::CTCSingleUserActionPoints(CThing&)` | 0x004E037C |
| 0x004E036C `CTCSingleUserActionPoints::GetClassTypeName() const` | 0x004D34DA |
| 0x004E0398 `CTCNamedUserActionPoints::CTCNamedUserActionPoints(CThing&)` | 0x004E241C |
| 0x004E03BF `CTCNamedUserActionPoints::GetClassTypeName() const` | 0x004D34ED |
| 0x004E0AFB `CTCGatherPointBuilding::CTCGatherPointBuilding(CThing&)` | 0x004E290E |
| 0x004E0B13 `CTCGatherPointBuilding::GetClassTypeName() const` | 0x004D4901 |
| 0x004E0B23 `CTCGatherPointRadialArea::CTCGatherPointRadialArea(CThing&)` | 0x004E2947 |
| 0x004E0B3B `CTCGatherPointRadialArea::GetClassTypeName() const` | 0x004D4914 |

- **No written function changes its selection,** so the kit has no HOME_CHANGE.tsv. The deleting destructors become pick-any by the language's rule.
- **Scaffolding.** `DestroyDiceGame` in 0x004DB3DB and `DestroyLevitation` in 0x004DE6B6 are never called and are marked "Fidelity: scaffolding, not retail". Each is a second use of the destructor and keeps VC7.1 from expanding it in the deleting destructor.

## Names

- **13 names change:**

| rows | now | at HEAD |
|---|---|---|
| 0x004DB417 0x004DB461 0x004DC021 0x004DC63D 0x004E037C 0x004E0968 0x004E09E4 0x004E241C 0x004E290E 0x004E2947 | the deleting destructor of the class | a free function |
| 0x007FFD60 | `CTCGatherPointRadialArea::IsPointInside(const C3DVector&) const` | `vfunc_28` |
| 0x007FFE80 | `CTCGatherPointRadialArea::OnSerialiseLeaf(CPersistContext&)` | `vfunc_1` |
| 0x004AB470 | `std::_List_base<CThing*>::_List_base(const allocator<CThing*>&)` | `ListNode_AllocateSelfLinked` |

- **The deleting destructors in the class tables.** The homes of all ten are rows of this kit, and all ten get the right name (HOME_NAME lines of vtgate2.py).
- **0x004AB470 is a best guess** and has a descriptive line.
  - Its one call is at 0x004DE6D1 in the constructor 0x004DE6B6, whose member LevitatingItems is a std::list<CThing*> by Ego_r.pdb.
  - `list(alloc)` 0x004AC030 has the same 32 bytes under its own name, with its own calls at 0x004A4915 and 0x004A53F7. The linker keeps one copy of each symbol, so a second function with the same bytes has another name. In STLport 4.6 that is the constructor of the list's base. Another element type is ruled out for that call.
  - ED1 had planned `??0CLevitatedItemList@@QAE@ABUSAllocator@@@Z`. Neither Ego_r.pdb, FableWin.pdb nor Ego_d.pdb holds the text CLevitatedItemList, so the name was not taken.
- **Search.** Every name was searched in the raw bytes of the three PDB files. 52 rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; 15 stand in FableWin.pdb and Ego_d.pdb (0x004D2B8D 0x004D31D8 0x004D34DA 0x004D34ED 0x004D45A1 0x004D4901 0x004D4914 0x004D6069 0x004D607C 0x004D608F 0x004DB433 0x004DE742 0x004E0350 0x004E0AFB 0x004E0B23); 0x004AB470 stands in none. The head of each row names the files that have its name.

## Tables

The class tables in the objects of the rows. "Slots" is the length in Fable.exe and in the object. The table goes with the class name through its RTTI.

| table | class | slots | rows |
|---|---|---|---|
| 0x0123F234 | CTCActionUseReadable | 32 | 0x004DA9D7 0x004DC021 0x004DC03D |
| 0x0124007C | CTCVillageMember | 28 | 0x004DAEE9 0x004DC63D 0x004DC659 |
| 0x0124093C | CTCDiceGame | 28 | 0x004D607C 0x004DB3DB 0x004DB417 |
| 0x012409B4 | CTCPlot | 28 | 0x004DB433 0x004DB461 |
| 0x0124156C | CTCCreatureItemLevitationBase | 32 | 0x004DE6B6 0x004DE6ED 0x004E0968 |
| 0x0124167C | CTCCreatureItemLevitationHero | 32 | 0x004DE742 0x004E09E4 |
| 0x01241EAC | CTCSingleUserActionPoints | 29 | 0x004E0350 0x004E037C |
| 0x01241F24 | CTCNamedUserActionPoints | 29 | 0x004E0398 0x004E241C |
| 0x01242264 | CTCGatherPointBuilding | 31 | 0x004E0AFB 0x004E290E |
| 0x012422E4 | CTCGatherPointRadialArea | 31 | 0x004E0B23 0x004E2947 |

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

- C_OPENTAB_4 takes CTCParticleAttacher, CTCNymph, CTCDayOrNightOnlySupport and CTCEmoteIcon.

## Landing

- Queue subject: land: ten thing components from the shared headers, @@NALL@@ rows
- Body: @@NALL@@ rows. 104 local class definitions are gone. Constructors, factories, class names, small overrides and destructors of ten components stand on their shared classes, with the class tables of Fable.exe. 13 functions get their right names.
