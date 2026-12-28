# C_TALKLEAF_1: CActionTalkBase::GetText is defined once, five rows use GetTCOfLeafType as FableWin.exe has it, and one constructor of a tree's base

Account C link-first kit, @@NALL@@ rows in three families that share no file: **talk** (0x00713290 0x007132C0 0x00714F60 0x00717450), **leaf type** (0x004AC030 0x005FE840 0x0068DD00 0x007032F0 0x00802E00 0x0082AFA0) and **tree** (0x004DBAAF). One shared header changed, two names.

**Open work, first.** The tests of 0x005FE840, 0x007032F0 and 0x00802E00 are models: they run a copy of the function that is written in the test, do not link the row's object and show nothing about its source.

**On top.**

- 0x00713290 becomes strong and engine/NTCScriptedControl_CActionTalkBase.h only declares GetText. The order in Fable.exe and in the object of FableWin.pdb, the reason for one unit, is in the table of "Talk".
- 0x00714F60 and 0x00717450 use engine/NTCScriptedControl_CActionOverheadTalkToThing.h, which C_ACTPTR_1 brought. At HEAD each had the class written out.
- 0x005FE840 uses a copy that differs from its home, the same copy as at HEAD: see "Copies that differ".
- Two copies outside the kit, in 0x00679560 and 0x0067C570, differ from the home 0x004DBAAF. They are as at HEAD, nothing refers to them, and DIFFCOPY_OK.txt has their proof lines: see "Copies that differ".

**Rows with real source changes:** 0x00713290 (the unit of the four talk functions) and 0x004AC030. 0x007132C0, 0x00714F60 and 0x00717450 include the unit. The five other rows of the leaf type change one define. 0x004DBAAF is one include in place of a free function.

## Talk

**What was wrong.** 0x00713290 is `NTCScriptedControl::CActionTalkBase::GetText() const` by all three PDBs. Our row had it as the free function `CCategory_GetHighlightedItemCountInCategory`. The shared header had the same function written in the class, so 0x007132C0, 0x00714F60 and 0x00717450 each carried a pick-any copy of it under its right name.

**What to read.** Only the file of 0x00713290. It defines the four functions; the other three rows include it.

| Row | Function | Number in tc_scripted_control.obj of FableWin.pdb | of Ego_r.pdb | Lines in tc_scripted_control.cpp |
|---|---|---|---|---|
| 0x00713290 | CActionTalkBase::GetText | 85 | 26 | 1415-1417 |
| 0x007132C0 | CActionTalkToThing::DisplayText | 112 | 29 | 2190-2232 |
| 0x00714F60 | CActionOverheadTalkToThing::DisplayText | 123 | 48 | 2311-2323 |
| 0x00717450 | CActionOverheadTalkToThing::Update | 124 | 68 | 2327-2361 |

- **Why one unit.** GetText was written in tc_scripted_control.cpp, not in the class: the line table of FableWin.pdb gives lines 1415 to 1417 of that file (coordinator/srclines.py), and the four functions stand in the object in the order of their lines. Fable.exe has GetText expanded in 0x007132C0 and 0x00714F60 and calls it four times in 0x00717450 (at 0x00717502, 0x00717529, 0x00717549, 0x00717568). Only a file that holds all four gives both and leaves the home strong.
- **engine/NTCScriptedControl_CActionTalkBase.h** only declares GetText now. The three users stand in the unit; no other landed row uses it. 60 rows outside the kit read the header: compiled with the old and with the new text, all 60 objects are equal.
- 0x007132C0 keeps its text, with one switch changed: FABLE_RETAIL_CTHING_GETTC_EXPANDED in place of FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN, which 0x00714F60 and 0x00717450 need. Its bytes stay equal.

## Leaf type

**What was wrong.**

- engine/CThing.h has two bodies for `CThing::GetTCOfLeafType<T>`. The older one, FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE, goes through `GetTC<CTCBase>(id, ptc)`.
- FableWin.exe shows the original, for example at 0x01CDF5C0: HasTC(id), GetTC(id) by reference, the compare of the class names, GFDebugPDynamicCast. C_GSITAB_1 added it as FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE_HASTC.
- With the older body, five of these rows' objects hold a copy of `GetTC<CTCBase>` 0x005943A2 with 112 bytes. The home has 73.

**What to read.**

- **0x004AC030 is written anew,** 10 lines for 251. HEAD's source copied the whole include list and two local filter classes of 0x004A3740, the older body's switch with them. The constructor needs only the list header.
- **One line in each of the five other files:** the define of the older body becomes the define of the new one.

| Row | Function | Copy of 0x005943A2 |
|---|---|---|
| 0x005FE840 | `CTCInventoryMap::ConstructRegionExitMarkers` | gone |
| 0x0068DD00 | `CInputProcessUseEnvironment::ProcessInput` | gone |
| 0x007032F0 | `CThingObject::OnCreate` | gone |
| 0x00802E00 | `CTCTargetingPlayer::SetPTargetedThing` | gone |
| 0x0082AFA0 | `CMiniMapDisplay::InitialiseRegionExitMarkers` | gone |
| 0x004AC030 | constructor of `list<CThing*>` from an allocator | had none; the row does not include CThing.h any more |

## Tree

**What was wrong.** 0x004DBAAF was the free function `Alloc_24ByteStruct_8`. It is the constructor of `_Rb_tree_base` for `map<EOpinionAttitudeType, float>`, the type of two maps in CShopDef: STLport 4.6 _tree.h sets the node's pointer to 0 and asks for a node, 0x18 bytes here.

**What to read.** The file is a thin row of 0x004E26BC `CShopDef::Alloc`, whose object holds the function.

**Why it is in this kit.** It was built with C_CARDVEC_1 first. Its new name makes step 6b list two copies outside, and a kit that has DIFFCOPY_REF.tsv, as C_CARDVEC_1, may not have such lines.

## Names

| Address | New | Old |
|---|---|---|
| 0x00713290 | `NTCScriptedControl::CActionTalkBase::GetText() const`, protected | `CCategory_GetHighlightedItemCountInCategory` |
| 0x004DBAAF | `std::_Rb_tree_base<pair<EOpinionAttitudeType const, float>, allocator<...> >::_Rb_tree_base(allocator const&)` | `Alloc_24ByteStruct_8` |

- **0x00713290:** in all three PDBs. No landed row called it by the old name.
- **0x004DBAAF:** in no PDB, because the PDB builds use another STL. The name follows from the template of STLport 4.6; the element from the one call, at 0x004DD3CB in the constructor of the tree 0x004DD3C4. It gets a line in descriptive_names.tsv.
- The leaf type rows change no name.

## Tests

- **Five rows have a new test that links the row's object:** 0x00713290 0x00714F60 0x00717450 0x004AC030 0x004DBAAF. 0x00713290 and 0x004DBAAF had their tests on the wrong name, the three others were models at HEAD.
- **0x00713290** is asked for four message indices: the text of that message copied exactly once, straight into the result, and nothing written.
- **0x00714F60 and 0x00717450:** every call is written down, with the text, the priority, the time and the fade that go to the emote icon, and compared with the whole list that is wanted. The strings must all be destroyed, and no byte of the action may change but the two flags. 0x00717450 is asked for seven places of the scroll, 21 and 22 of 46 among them, and for the four ways out.
- **0x007132C0:** the same checks as at HEAD. The file holds three more functions, so the test supplies their callees; each ends the test with an error if it is reached.
- **0x004AC030** is asked for one allocation of 12 bytes, both links, and no write to the value of the header node or outside the list.
- **Control.** In the objects of these five rows, 0x007132C0 and 0x004DBAAF one instruction at a time was changed (a jump turned round, a constant or a field's offset raised by 4) and the test linked with it: 119 changed objects, 108 fail. The 11 that pass do the same as the function:

| row | changed instruction | why the function does the same |
|---|---|---|
| 0x004DBAAF | `and` of the pointer with 4, not 0 | the block's address is written over it |
| 0x004AC030 | the first store of 0 to the header's address stores 4 | the block's address is written over it |
| 0x00714F60 0x00717450 | the end of the component map, and the id that the found entry is compared with | HasTC is true before, so LowerBound finds the entry of that id |
| 0x007132C0 | three `true` arguments are 5, and the length of a compare with "" | each is only tested for 0; the compare ends at the first byte |
| 0x00717450 | the constant of the division by 10, 0x66666667 + 4 | the quotient is the same for every time below 370 million updates |

- The tests of 0x0068DD00 and 0x0082AFA0 are as at HEAD and link the row's object; they were not put through this control.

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

## Copies that differ

- 0x005FE840 uses its copy of `vector<CUIMiniMapMarker>::_M_insert_overflow`, which differs from the home 0x006182F0. It is the same copy as at HEAD, so no new difference comes in.
- **0x00679560 and 0x0067C570,** two rows outside the kit, hold a copy of 0x004DBAAF, 27 bytes, the home has 22. No call or data reference in the two objects goes to it. 0x00679560 is the constructor of COpinionReactionManagerDef, compiled for speed with its trees expanded, so VC7.1 writes the unused copy for speed too; 0x0067C570 only includes that file. DIFFCOPY_OK.txt has the proof lines (emu_valid.py: same behaviour, 90 runs each). The two rows hold such copies of 0x00451135 and 0x00451957 since C_TREEBASE_1.
- Cures tried on the file of 0x00679560; the own function has its 472 bytes in all three:

| at the end of the file, or before the constructor | result |
|---|---|
| `#pragma optimize("s", on)` | the eight differing copies of the two trees' functions are equal, 0x004DBAAF among them; seven others that are equal at HEAD differ (0x0067AF20 0x0067AF90 0x0067B000 0x0067B630 0x0067B6C0 0x0067B750 0x004AB420) |
| the same and `optimize("y", off)` | those seven differ, and the two trees' constructors 0x004DD3C4 and 0x00451957 too |
| `extern template` for the two trees and their bases | no change |

## Open work

- **0x00679560:** a form in which each tree's functions have the size of their homes. The three settings above do not give it.
- **0x0064DD9A** (`CDrawMiniMap::UpdateRegionExitNames`) and **0x00518DC0** (`CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>::operator()`) keep the older body. 0x0064DD9A uses its own copy of 0x00518DC0, which differs from the home at HEAD. 0x00518DC0 has no line in self_symbols.tsv yet, so with it in a kit step 6b counts that copy as a clash. With the new body, the three switches of 0x00518DC0 and `#pragma optimize("", on)` at the end of the file, 0x0064DD9A stays equal and the copy is equal too, but then push_back 0x00656EF2, the pair's constructor 0x0065470C and three more that are equal at HEAD differ. The two rows need one kit in which those are cured too.
- **0x004A3740** (`CWorld::UpdateRegionLoad`) keeps the older body too: with the new one it has 8908 bytes, Fable.exe 8948. When both rows are cured, the older body can go.
- GetSpeechDurationSeconds was written in the .cpp file too (lines 1427 to 1429 by FableWin.pdb), and so were GetNarrator and SkipCurrentMessage (account A). The unit has GetSpeechDurationSeconds as an inline function, as 0x007132C0 has it at HEAD.

## Landing

- Queue subject: land: CActionTalkBase::GetText is a strong function under its PDB name; five rows use FableWin's GetTCOfLeafType; one tree constructor has its name
- Body: @@NALL@@ rows. 0x00713290 was called CCategory_GetHighlightedItemCountInCategory. It is defined out of line in one file with its three users 0x007132C0, 0x00714F60 and 0x00717450, and the shared header only declares it. The older body of CThing::GetTCOfLeafType left a copy of GetTC<CTCBase> in the objects that differs from 0x005943A2; five rows lose it and stay equal. The constructor of list<CThing*> 0x004AC030 is one explicit instance on the list header. 0x004DBAAF was called Alloc_24ByteStruct_8; it is the constructor of STLport's _Rb_tree_base for map<EOpinionAttitudeType, float>.
