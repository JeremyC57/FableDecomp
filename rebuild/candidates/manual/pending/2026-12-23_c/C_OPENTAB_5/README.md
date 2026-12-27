# C_OPENTAB_5: in-game menu, quest screen, weapon component, the 3D views and CEnvironment from the shared headers

Account C link-first kit, 58 rows: 50 edited and eight that join without a change of their own (see "On top"; the build got them on its --model list). Part four; C_OPENTAB_1, C_OPENTAB_2 and C_OPENTAB_3 are the parts before it.

**Two families in one kit.** They share no file, no header and no row. Family A has 36 rows: CTCInGameMenu, CTCQuestCompletionUI, CTCWeapon, CInputProcessControlSpirit, std::map<CWideString, bool> and the views of NDisplayView. Family B has 14 edited rows and the eight that join: CEnvironment and the classes that its constructor needs.

**Not whole: 0x006B42F0.** `CEnvironment::RenderUpdate` joins without a change and stays as at HEAD. Its object has a copy of `vector<CThemeChannel>::resize(n, value)` that the row uses and that differs from the home 0x006B6D90: the copy has 108 bytes, the home 112. They part at the second byte, 0x006B6D91: `mov ebx,[ecx]` in the copy, `push esi` in the home. The copy calls `erase`; the home has it expanded (calls of 0x006B65C0 and 0x006B6610 at 0x006B6DCB and 0x006B6DDC). The object is identical to HEAD's, compared section by section. The pair has its line in link_order_first.tsv, so the home is linked. The row does not count as whole.

**Claims.** The claim lines name family B's rows and headers under C_OPENTAB_6. That name is not used for a kit.

**Order.** engine/CIDrawEnvironment.h stands on the text of C_OPENTAB_2.

## What was wrong

- The rows declared their classes in the file, 173 class definitions in all: 104 in family A, 69 in family B (counted in the sources of HEAD, nested ones included). The class tables in the objects had only the slots that a row needed.
- 17 rows had a name that is not the function's: see "Names".

## What to read

- **13 rows have a body of more than one line, or helper text:** 0x0047DF8A 0x0047E07F 0x005DA6A0 0x005E4030 0x005E41E0 0x0069E870 0x0069E940 0x006B3350 0x006B4900 0x006B84B0 0x00887330 0x00887380 0x00887A30
- 21 rows are one function with a body of one line on the shared class.
- 7 rows have no body of their own, only the instance of an STLport template: 0x004857BC 0x00485AC5 0x00486055 0x006B6E10 0x006B6F50 0x006B7130 0x006B7290
- 9 rows are thin: they include another row's file (table below).

## What changes

- **Shared classes.** No row declares a class of its own any more. All 11 class tables in the objects have the length of Fable.exe and the right function in every slot, the pure slots included (tabchk.py; the list is under "Tables").
- **Three headers are new** (family A): engine/NDisplayView_CViewBase.h, NDisplayView_CView3DBase.h and NDisplayView_CView3DThirdPerson.h. Base and class table come from the RTTI of Fable.exe, members and access from Ego_r.pdb and FableWin.pdb.
- **CView3DBase's constructor stands in the file of 0x0069E940,** as an inline function. Both constructors were written in display_view_3d.cpp (lines 25 to 27 and 176 to 177 by the line table of FableWin.pdb). The first has its own copy at 0x0069E910, which no row has yet ("Open work"); in CView3DThirdPerson's constructor 0x0069E940 it stands expanded:
  - 0x0069E945 stores CView3DBase's class table 0x0125C7E0; 0x0069E968 stores CView3DThirdPerson's 0x0125C7F8 over it, as the last step. What lies between belongs to the base.
  - 0x0069E94B to 0x0069E95A set the members of CameraMovementInfo: NoUpdates, MovementVectorValid and two flags in each of the two cameras.
  - 0x0069E95D calls `GetDisplayEngine` 0x00640030; 0x0069E962 reads the 3D engine from the result at +0x2C, and 0x0069E965 stores it in PEngine at +4.
- **These headers get opt-ins,** all off by default:

| family | header | opt-in | what it adds |
|---|---|---|---|
| A | engine/CTCInGameMenu.h | FABLE_RETAIL_CTCINGAMEMENU_LIFETIME | the whole class by the class records, every member under its type |
| A | engine/CTCQuestCompletionUI.h | FABLE_RETAIL_CTCQUESTCOMPLETIONUI_LIFETIME | constructor, destructor, factory, class name and the other overrides |
| A | engine/CTCWeapon.h | FABLE_RETAIL_CTCWEAPON_LIFETIME | private constructor, factory, class name and the other overrides. It stops with an error beside FABLE_RETAIL_RANGED_COMBAT_FIXTURE_PASS27, which has its own constructor |
| B | engine/CEnvironment.h | FABLE_RETAIL_CENVIRONMENT_LIFETIME | the base CIDrawEnvironment, the constructor's members under their types, `BuildThemes`; the destructor is not declared, it is the compiler's own |
| B | engine/CEnvironmentLookupTexture.h | FABLE_RETAIL_CENVIRONMENTLOOKUPTEXTURE_LIFETIME | the constructor's declaration and the destructor with its body, expanded in 0x006B3350 (an inline function: environment_theme.hpp, line 22, by FableWin.pdb) |
| B | engine/CIDrawEnvironment.h | FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_IMPLICIT | CThemeChannel's constructor and destructor are not declared: the compiler makes them (both PDBs) |
| B | engine/CEnvironmentThemePriorityStack.h, CEnvironmentSpellEffectInterface.h, CEnvironmentSpellEffectInterpolator.h, NScreenEffect_CScreenEffectPriorityStack.h | ..._CTOR | the declaration of the constructor |

- **One file for a class.** The thin rows include the file that makes VC7.1 write their function:

| file | thin rows |
|---|---|
| 0x0047E07F `CTCInGameMenu::~CTCInGameMenu()` | 0x004861C3 |
| 0x005DA6A0 `CTCWeapon::CTCWeapon(CThing&)` | 0x005DAE20 0x005DAE40 |
| 0x005E4030 `CTCQuestCompletionUI::CTCQuestCompletionUI(CThing&)` | 0x005E9800 |
| 0x006A9140 `CInputProcessControlSpirit::CInputProcessControlSpirit(const CInputProcessGameBaseInit&)` | 0x006A91D0 |
| 0x006B4900 `CEnvironment::CEnvironment(const CGameDefinitionManager&)` | 0x006B7360 0x006B7380 |
| 0x00887A30 `NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::ProcessTransitions()` | 0x00886430 0x00887B00 |

- **0x005DAE40 loses the compiler flag /Oa** (catalog). It is a thin row of 0x005DA6A0, which is compiled without it, and the gate wants the same flags for both. Its 35 bytes equal Fable.exe without the flag.
- **0x00886430, 0x00887A30 and 0x00887B00 are one file.** They were written in environment_theme.cpp, lines 520 to 530, 444 to 478 and 706 to 713 (line table of FableWin.pdb). Fable.exe expands `SetDefaultThemeWeight` 0x00886430 in both `ProcessTransitions` functions, the entry's 0x00887A30 and the stack's 0x00887B00. With the three functions in one file VC7.1 does the same, and the header needs no body. At HEAD `SetDefaultThemeWeight` has two strong definitions, in 0x00886430's object and in 0x00887B00's; now it has one.
- **One written function goes from strong to pick-any,** the only one of the ten under "Proof" that needs a line in HOME_CHANGE.tsv: `CEnvironment::~CEnvironment()` 0x006B7380. Both PDBs mark it as the compiler's own. Its one caller is the deleting destructor 0x006B7360, call at 0x006B7363; no table points to it.
- **The other nine need no line.** Four are templates: the three constructors of std::map<CWideString, bool>, 0x004857BC, 0x00485AC5 and 0x00486055, and `__destroy_aux` 0x006B6F50. The five deleting destructors become pick-any by the language's rule.
- **No scaffolding** is in the sources of this kit.

**On top.** The offset of OldWindSpeed was wrong in the shared header engine/CEnvironment.h under the old switches _UPDATE and _TICKSTATES: +0xC19 in place of +0xC1C of the tick state. 0x006B2B44 in Fable.exe writes the member at +0xC70 of CEnvironment, and the tick state starts at +0x54. Ego_r.pdb has OldWindDirection at 3229 and OldWindSpeed at 3244 of the tick state, 15 bytes apart, and so has the header now: +0xC0D and +0xC1C. Fable.exe says the same: in the assignment of the tick state 0x006B63C0, `lea edx,[ebx+0C0Dh]` at 0x006B64CC and `lea eax,[esi+0C0Dh]` at 0x006B64D4 take OldWindDirection, `mov eax,[ebx+0C1Ch]` at 0x006B64E8 and `mov [esi+0C1Ch],eax` at 0x006B64EF copy OldWindSpeed. No instruction from 0x006B0000 to 0x006B9000 has the displacement +0xC19. No row reaches the member. Eight rows see the text of it, 0x006B2CA0 0x006B3FF0 0x006B42F0 0x006B7310 0x006B7320 0x006B7330 0x006B7340 0x006B7350; they are in the kit without a change of their own. The two that use it, 0x006B2B10 and 0x006B63C0, still have local classes (see "Open work").

- **0x006B6E10 changes only in the comment.** `CEnvironmentThemePriorityStack(const CEnvironmentThemePriorityStack&)` was a second name for 0x006B6840; the rows of the kit call that function by its own name now, the copy constructor of the vector. The object of 0x006B6E10 holds an unused pick-any copy under the old name, as at HEAD, and the binding line of the old name can only go when the row is in the kit.

## Names

- **12 names change in family A:**

| rows | now | at HEAD |
|---|---|---|
| 0x004861C3 0x005E9800 0x006A91D0 0x005DAE20 | the deleting destructor of the class | a free function |
| 0x004D559D 0x004D3C91 | `static CTCBase* Alloc(CThing&)` of CTCInGameMenu and CTCWeapon | the free functions `CTCInGameMenu_Alloc` and `CTCWeapon_Alloc` |
| 0x0047DF8A | `CTCInGameMenu::CTCInGameMenu(CThing&)` | with a `CThing*` |
| 0x005DA6A0 | `CTCWeapon::CTCWeapon(CThing&)`, private | public, with a `CThing*` |
| 0x0069E870 | `NDisplayView::CView3DBase::UpdateCameraMovementInfo(const CCamera&)`, protected | public, without the namespace |
| 0x004857BC | `std::_Rb_tree_base<...>` of std::map<CWideString, bool>, constructor | `ListNode_AllocateCircularNode` |
| 0x00485AC5 | `std::_Rb_tree<...>` of the same map, constructor | `ListNodeOwner_00485ac5::ListNode_Initialize_Circular` |
| 0x00486055 | `std::map<CWideString, bool>::map()` | `std::map_T_00486055::map` |

- **Five names change in family B:**

| row | now | at HEAD |
|---|---|---|
| 0x006B7360 | the deleting destructor of CEnvironment | a free function |
| 0x006B3350 | `CEnvironment::BuildThemes()`, private | `CEnvironmentNativeView::BuildThemes`, public |
| 0x006B84B0 | `CEnvironmentSpellEffectInterpolator::CEnvironmentSpellEffectInterpolator(CEnvironmentSpellEffectInterface*, CEnvironment*)` | `CScreenEffectOwner_006b84b0` |
| 0x00887330 | `NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::SetTheme(long)` | `SetOnlyTheme`, a name that none of the three PDB files has |
| 0x006B6F50 | `std::__destroy_aux<NEnvironmentInternal::CEnvironmentThemePriorityStack*>` | the same function over `CRetailVector<Record30>` |

- **0x00887330** has two calls in Fable.exe, in 0x006B4900 and 0x00887A30. Both rows are in the kit, and no landed source keeps the old name. The test of 0x00887A30 has a model of its own and still says SetOnlyTheme.
- **The deleting destructors in the class tables.** The homes of all five are rows of this kit, and all five get the right name (vtgate2.py reads slot 0 of each of these tables as OK, with equal bytes).
- **Planned names of the other accounts.** ED1 had planned the same names as here for 0x004D3C91, 0x006B3350 and 0x006B7380.
- **Search.** Every name was searched in the raw bytes of the three PDB files; the head of each row names the files that have its name.
  - Family A: 30 rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; four stand in FableWin.pdb and Ego_d.pdb (0x00486055, 0x005DAE40, 0x0069E850, 0x0069E860); 0x004857BC and 0x00485AC5 stand in none.
  - Family B: ten rows stand in all three; 0x006B7290 stands in FableWin.pdb and Ego_d.pdb; 0x006B7130, 0x006B6F50 and 0x006B6E10 stand in none.
- **Best guesses, each with a descriptive line:** 0x004857BC, 0x00485AC5 and 0x006B6F50. They are instances of STLport 4.6 templates; the PDB builds use another STL. The name of 0x006B7130 does not change.

## Tables

The class tables in the objects of the rows. "Slots" is the length in Fable.exe and in the object. The table goes with the class name through its RTTI.

| table | class | slots | rows |
|---|---|---|---|
| 0x01236804 | CTCInGameMenu | 28 | 0x0047DF8A 0x0047E07F 0x004861C3 |
| 0x01237F14 | CIntelligentPointer<const CThingPlayerCreature> | 1 | 0x006A9140 0x006A91D0 |
| 0x01238C6C | CIntelligentPointer<CThing> | 1 | 0x006B4900 0x006B7360 0x006B7380 |
| 0x012554FC | CTCWeapon | 28 | 0x005DA6A0 0x005DAE20 0x005DAE40 |
| 0x0125589C | CTCQuestCompletionUI | 28 | 0x005E4030 0x005E41E0 0x005E9800 |
| 0x0125C7CC | NDisplayView::CViewBase | 4 | 0x0069E940 |
| 0x0125C7E0 | NDisplayView::CView3DBase | 5 | 0x0069E940 |
| 0x0125C7F8 | NDisplayView::CView3DThirdPerson | 5 | 0x0069E940 |
| 0x0125D110 | CInputProcessControlSpirit | 9 | 0x006A9140 0x006A91D0 |
| 0x0125D4E4 | CIDrawEnvironment | 2 | 0x006B4900 0x006B7360 0x006B7380 |
| 0x0125D53C | CEnvironment | 6 | 0x006B4900 0x006B7360 0x006B7380 |

## Tests

- **One test changes, 0x006B7290.** The object holds the element's copy constructor and destructor now, which HEAD's test defined itself. The new test gives each stack two entries with weights and asks for: a copy at the end with storage of its own at both levels, the pointers after the spare room and after the growth, and each old block freed exactly once. It fails with seven wrong objects in place of the row's (shallow copy at either level, old elements never or twice freed, old block never or twice freed, wrong order); all seven were compiled and run.
- The other tests are as at HEAD.

## Proof

- **Bytes.** All 58 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 16 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** Four copies differ from their home, all four as at HEAD. One is used: `vector<CThemeChannel>::resize` in 0x006B42F0 (see the top). Three in 0x005E41E0 are used by nothing: `_List_base<NUISystem::CList*>::clear` (home 0x004855A3), and `erase` and `clear` of vector<NUISystem::CComponent*> (0x00485AA7, 0x00485D25). **Five new copies, unused, are no gap:** 0x006B4900, 0x006B7130, 0x006B7290, 0x006B7360 and 0x006B7380 hold the copy constructor of CEnvironmentThemePriorityStack, which the compiler makes, 19 bytes. A comparison with 0x006B6840 lists them, because HEAD gives that name to 0x006B6840; from this kit on the name stands for no address of Fable.exe. 0x006B6E10 holds the same copy already at HEAD. Every other copy equals its home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 10 homes, 0x004857BC, 0x00485AC5, 0x00486055, 0x004861C3, 0x005DAE20, 0x005E9800, 0x006A91D0, 0x006B6F50, 0x006B7360, 0x006B7380, go from strong to pick-any. 5 of them are deleting destructors (0x004861C3 0x005DAE20 0x005E9800 0x006A91D0 0x006B7360), which VC7.1 always makes pick-any. 4 are members of class templates (0x004857BC 0x00485AC5 0x00486055 0x006B6F50): the language rule makes them pick-any. 0x006B7380, the destructor of CEnvironment that the compiler makes, stands in HOME_CHANGE.tsv and on the MAY list of home_change.py. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 58 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 322 landed rows outside the kit include one of the 10 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Call targets (step 4c).** 281 references to landed or bound functions, 0 to a wrong address or value. Seven go to a home whose own row still has another name; the bytes and addresses are right: 0x005E41E0 to 0x004B8C00, 0x006B3FF0 twice to 0x006B63C0, 0x006B42F0 to 0x006B5FB0 and 0x004012BC (`_atexit`), 0x006B7380 twice to 0x00401400 (the vector destructor helper `??_I`). The copies of ~CEnvironment in 0x006B4900 and 0x006B7360 call 0x00401400 in the same way.
- **Things (ROWDATA).** 58 rows read, 49 things compared, 0 rows differ, 0 not read.
- **Local models.** local_models.py: 50 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 24 addresses that got a name: 19 end as agree_pdb, 3 end as agree_descriptive, 2 end as split_fixable.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): One name. 0x00485AA7 `vector<NUISystem::CComponent*>::erase` takes and returns plain pointers in STLport 4.6; the PDB builds use another STL with iterator classes.

**LEFT.tsv.** No line: the build proved all 58 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- **0x006B3FF0** has a strong body of CEnvironment::GetRainStrength beside its home 0x006B2BD0, as at HEAD; the kit does not change it. Fable.exe calls 0x006B2BD0 at 0x006B227F and 0x007B1DB8 and expands it in 0x006B3FF0. It was written in environment.cpp, lines 276 to 279 by FableWin.pdb, in line order, so the home is rightly strong; the cure is one unit with 0x006B3FF0.
- **0x006B42F0** is not whole: see the top.
- **0x006B2B10 and 0x006B63C0** of CEnvironment keep their local classes. The names of 0x006B63C0 and 0x006B5FB0 lack the outer class.
- **0x0069E910 is a missing row:** `NDisplayView::CView3DBase::CView3DBase()`, 44 bytes, up to 0x0069E93B. It stores the class table 0x0125C7E0 at 0x0069E915 and stands right before 0x0069E940. No call goes to it; it stands in agents/A/for_c/UNCATALOGUED_STARTS.tsv. The cure is one unit with 0x0069E940: the function written out of line and VC7.1 expanding it there.
- **0x0069E980** `CView3DBase::Render` stays out of the kit. It calls 0x0069E870 as a public member; both PDBs have it protected.
- **Old names in rows outside the kit.** Their bindings stay valid: 0x0049166E calls 0x00485D30 as `CEnginePrimitiveHandleVector::CEnginePrimitiveHandleVector`, 0x009E2E30 calls 0x0099A2F0 as `N_0099a2f0::CBaseObject::CBaseObject`.

**Gate.** The full gate passed on FullDecomp-C ed64a4c80e; stage sha 9ce197fff803382065fe5324d20d40eaed8bfe69.

## Landing

- Queue subject: land: in-game menu, quest screen, weapon component, 3D views and CEnvironment from the shared headers, 58 rows
- Body: 58 rows. 173 local class definitions are gone. Constructors, destructors, factories, class names and small overrides stand on their shared classes, with the class tables of Fable.exe; three new headers hold the views of NDisplayView. 17 functions get their right names, and the offset of CEnvironment's OldWindSpeed is corrected in the shared header.
