# C_SHARED_1: 33 functions that stood under shared or made-up names get their own, on the shared headers

Account C kit (second builder machine). 38 changed rows, seven changed headers, no new header, no new row. Built with `respell_batch.py prep / build` at 7018e0d698, gated at 7f07c9d28f. First kit of the list `SHARED_NAMES.tsv` (one name on several functions with different code).

**On top: what needs reading**

- **33 functions change their name.** `HAND.tsv` in `logs/` has old and new; section 2 has the evidence of each. 17 of the new names stand in a PDB name set, 16 do not: 14 are members of STLport, whose source the PDB builds do not use, and two are of libpk, which stands in no PDB. The five other rows (0x00475DFA, 0x0076CC00, 0x0088B7A0, 0x008DF3A0, 0x009A7B70) had their right name; they call functions of this kit.
- **17 lines in `DESCRIPTIVE.tsv`:** those 16 and 0x0073DEC0, whose name is in FableWin.pdb and Ego_d.pdb, but whose place rests on the address order alone.
- **0x00475DFA loses a pragma.** It calls `resize` 0x00475E92 and has its own copy of it. With `#pragma optimize("y", off)` that copy had a frame pointer, 64 bytes instead of 62. Without the line the copy is equal to 0x00475E92, and the row's own function stays equal. `/d2inlS18` is still the smallest budget: `/d2inlS9` gives 137 bytes, S10 to S17 give 141, S18 gives 152. The `// Inline-budget:` lines say so now; they said that S10 to S17 are like S9.
- **Four rows no longer lean on a `__declspec(noinline)` of a header switch, or say why one stands there:**
  - 0x00A98600 and 0x00B840A0, `resize(n)`, take the flag `/Gr`. The landed neighbours 0x00A97AB0 and 0x00B83970, `_M_insert_overflow` of the same two vectors, have it already, and the free STLport functions these members call are `__fastcall` in Fable.exe. Nine keyword and budget switches are gone; the one switch left, `FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD`, is STLport's own dispatch. Tried in this order, the same result for both rows:

    | Form | Row | Used copies that differ from their home |
    |---|---|---|
    | no switch, no flag | 32 bytes, equal | 3: `resize(n, value)` 91 bytes, `_M_fill_insert` 304, `_M_insert_overflow` 254 |
    | `_M_fill_insert` declared only | 77 bytes, not equal | 0 |
    | STLport's `__copy_backward` dispatch, no flag | 32, equal | 3 |
    | `/Gr`, no switch | 32, equal | 1: `_M_fill_insert` 298 instead of 300 |
    | `/Gr` and STLport's `__copy_backward` dispatch | 32, equal | 0 |

    No `/d2inl` budget is needed.
  - 0x009A7B70: `FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE` is gone. VC7.1 calls the clear of the list by itself; the object is the same without the switch.
  - 0x0076D7B0: `FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE` stays, because the shared header has STLport's body of `remove` under no other switch. Its keyword does nothing here: the object is the same with the keyword taken out of the header (all sections compared, references too). The row says so.
- **0x0076D7B0 still writes `operator==` of two `CIntelligentPointer` itself.** `CIntelligentPointer.h` has it under `FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST` alone, and that switch also turns `std::_Destroy` of `fable_containers.h` into `__fastcall`: the row stays equal (87 bytes), but the object gets `_Destroy` under another name. All else in it is the same.
- **0x008DF3A0 and 0x0076CC00 take their last own declarations from shared headers:** `CCreatureAction_ScorpionTailPlunge` from its own header, `std::find` from `fable_algorithm.h` (`FABLE_RETAIL_STLP_FIND`). Both objects are the same as with the local texts, compiler label numbers apart.
- **0x009D31B0 is `multimap<CCharString, unsigned long>::clear`.** FableWin.pdb and Ego_d.pdb have this in `lib_bank_file.obj`, in the spelling of their own library: `?clear@?$_Tree@V?$_Tmap_traits@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@$00@std@@@std@@QAEXXZ`. The `$00` is the flag of a multimap. The clear of the tree itself is 0x005795C3.
- **0x009AAD20 is the clear of the tree, not of the set.** 0x009AA880, its `_M_erase`, is called only by it, by itself and by three destructors (0x009A7B70, 0x009AB7C0, 0x009AC3C0), and nothing calls 0x009AAD20. No code of Fable.exe clears that set, so `set::clear` would never be made, while the clear of the tree comes with `~_Rb_tree`. 0x009AACE0, the same form for `map<CCharString, CCharString>`, has callers and stays.
- **0x0043FE40 is the clear of `list<NPlayerGui::CScreenMessage>`,** not of a list of `CWideString`. All its callers fit: 0x0043A570 (`~CPlayerGui`, for the member `ScreenMessages`), 0x00440650 and 0x00440D40 (the two destructors of that list).
- **0x00440650 and 0x00440D40 are thin rows of 0x0043A570 now,** as 0x004405D0, 0x00440CB0 and 0x00444F20 are already. All five include the same file, `00/43/CPlayerGui_CPlayerGui_0043a570.cpp` (`units.py`: 0 to look at; one row pointed at the file of 0x00440CB0 is noticed).
- **0x00C258D0 goes to `CVector3` alone.** It tests for the zero vector first, so it is another function than `C3DVector::GetMagnitudeAndNormalise` 0x00A14480. Its only caller is 0x00C1D4E0, which normalises the three axes of a libpk matrix (`NormaliseAxes`, descriptive).
- **26 homes turn from strong to pick-any.** 22 of them are members of templates, functions made from templates or a deleting destructor. They are (gate step 7d): templates 0x004404B0, 0x00440650, 0x00440D40, 0x00470A28, 0x00475E92, 0x00591F62, 0x00593764, 0x00656F6D, 0x0070B8A0, 0x0073DEC0, 0x007CBC20, 0x007CBC80, 0x009AA880, 0x009AAD20, 0x009AB7C0, 0x009AC3C0, 0x009D31B0, 0x00A98600, 0x00B840A0, 0x00F34C50, 0x00F35450; deleting destructor 0x00592701. The other four have a line in `HOME_CHANGE.tsv`: 0x00403510 `~CSystemManagerInit`, 0x0073CF70 `~CIcicleData`, 0x0078DF30 and 0x007936C0 `~PerCreatureInfo`. The class records of Ego_r.pdb and FableWin.pdb mark all four as compiler-generated, and FableWin.pdb has no source lines for them.
- **The strong members have source lines in `.cpp` files of FableWin.pdb** (`srclines.py`): `thing_creature_ai.cpp` 227-229 (0x006D5AC0), `animate_thing.cpp` 685-688 (0x0070D510), `tc_enemy.cpp` 113-131 (0x0076CC00), `ai_brain.cpp` 448-466 (0x0088B7A0), `creature_modes.cpp` 2394-2430 (0x008DF3A0), `ai_state_group.cpp` 55-62 (0x008FCF30), `lib_bank_file_manager.cpp` 41-43 (0x009A7B70).
- **47 moves in the name tracker (`EXPECTED_MOVES.tsv`), none from an agreed state to an open one.** The builder's own forecast differs in 18 of them; the file states what the tracker says with the whole kit applied:
  - 17 functions become `agree_descriptive`: 0x00440E00 (`erase` of `vector<C2DVector>`, which has a descriptive line since earlier; a row of this kit names it now) and 16 rows of the kit with a line in `DESCRIPTIVE.tsv`. The forecast does not know these lines and says `agree_std`, `agree_pdb` or nothing. The 17th line is that of 0x0070B8A0, which stays open: six rows outside the kit still call it by names of their own (section 3).
  - 0x00A3F470 goes from `standin` to `agree_unverified`. It is not in the kit. It was one of seven functions called `Pair::Destroy`; the other six have their own names now, so the name stands on one function. It is still not proven.
  - Ten functions that the build log calls `catalog_standin` read `agree_pdb` in the end, 0x0073DEC0 excepted: `ORACLE_EDITS.tsv` corrects their old catalog names before the tracker runs.
- **Two copies that nothing uses stay, with proof (`DIFFCOPY_REF.tsv`, `DIFFCOPY_OK.txt`):** the clear of the tree in 0x009D31B0 (home 0x005795C3) and `erase` in 0x0076D7B0 (home 0x006550E2). Fable.exe has both homes compiled for size, the rows for speed. Both homes stand first in `link_order.txt`, so no order pair is needed.
- **Six unused copies in rows outside the kit differ from homes of this kit** (gate step 6b prints them as pre-existing outside copies, `OUTSIDE_COPIES.txt` in its run folder). Two functions, each compiled for size, with copies compiled for speed:

  | Home | Outside row | Bytes, home / copy | Used | What the copy does differently |
  |---|---|---|---|---|
  | 0x00475E92 `vector<C2DVector>::resize(n, value)` | 0x00AE7B10 | 62 / 66 | no | nothing: the same code, compiled for speed |
  | 0x00592701 deleting destructor of `pair<CCharString, CCharString>` | 0x0076E620, 0x00770090, 0x007701C0, 0x007704A0, 0x00770AA0 (the five copies are IDENTICAL, `comdat_cmp.py`) | 28 / 40 | no | nothing: it has `~pair` expanded, two calls of `~CCharString`, where the home calls 0x00591F62 |

  The five conditions for unused copies, for each of the six:
  - (a) Nothing in the object refers to the copy (step 6b).
  - (b) It stands there at HEAD under this very name and the kit leaves it alone: each of the six objects, compiled with the headers of HEAD and with those of the kit, has the same code, data and references in all sections.
  - (c) It does the same as the home: `emu_valid.py`, 45 runs for `resize` and 89 for each copy of the destructor, every block run, 7 of 7 and 6 of 6 deliberate mistakes found (`DIFFCOPY_OK.txt`, `logs/control/emu.txt`).
  - (d) The home comes first in `link_order.txt`: 0x00475E92 in line 3423, 0x00AE7B10 in 37867; 0x00592701 in line 10316, the others from line 19786 on (0x00770AA0 is a thin row of 0x0076E620 and has no line of its own).
  - (e) Removing it was tried and fails:
    - 0x00AE7B10: with `resize(n, value)` declared only, the row calls it and has 23 bytes instead of 75. A specialisation with STLport's text, compiled for size, does make the copy equal and keeps the row; it is library text by hand for a copy that nothing uses, so it was left out, as in the two rows below.
    - The destructor comes with STLport's `p->~pair()`; declaring `~pair` alone changes nothing. Compiled for size from the end of the file on, 0x00770090 has 30 bytes instead of 57, 0x007701C0 30 instead of 57 and 0x007704A0 172 instead of 203. In 0x0076E620 and 0x00770AA0 the row stays equal and this copy becomes equal, but three other copies that are right today become wrong (0x0076FDE0, 0x00440C40, 0x00770090).
- **One call has another spelling than its home:** 0x00656F6D calls `_M_fill_insert` of `vector<T, allocator<T> >`; the home 0x006568F2 stands under `vector<T>` without the allocator and is not in the kit (section 3).
- **Seven changed headers, each by a switch that is off by default:**
  - `CAIStateGroupBase.h`, `FABLE_RETAIL_CAISTATEGROUPBASE_UPDATEMAIN`: `UpdateMain`, and `IsTerminated` in the class as in FableWin.pdb.
  - `CAnimateThing.h`, `FABLE_RETAIL_CANIMATETHING_CLEARCOMBINATIONANIMS`: takes the place of `.._CLEARQUEUES` and its invented member `ClearQueues`; only 0x008DF3A0 used that.
  - `CMatrix3x4.h`, `FABLE_RETAIL_CMATRIX3X4_NORMALISEAXES`; `CTCEnemy.h`, `FABLE_RETAIL_CTCENEMY_REMOVEENEMYTHING`; `CThingAICreature.h`, `FABLE_RETAIL_CTHINGAICREATURE_INITCREATUREPOSITION`; `fable_retail_banks.h`, `FABLE_RETAIL_CBANKFILEMANAGER_DTOR`; `libpk/CGridCursor.h`, `FABLE_RETAIL_CVECTOR3_GETMAGNITUDEANDNORMALISE`: one member each.

## 1. What changes, and why

**Problem.** Names such as `Pair::Destroy`, `Dest_val` or `CActiveFile_OnReadFinished` stood on several functions with different code, so a link would have joined them. The rows had local models of their classes.

**Change.** Each function has its own name and uses the shared headers. The bodies of the members of STLport come from `stlport/`. No row's own function changes a byte.

- 0x00A98600 and 0x00B840A0 are `resize(n)` of two vectors of counted pointers. The body of the overload with a value is visible, and VC7.1 calls it by itself.

## 2. Evidence of the names

"Three PDBs" are Ego_r.pdb, FableWin.pdb and Ego_d.pdb; "two PDBs" are FableWin.pdb and Ego_d.pdb. The names of all rows were searched in the three files.

| Function | Name | Evidence |
|---|---|---|
| 0x00403510 | `CSystemManagerInit::~CSystemManagerInit` | two PDBs (main.obj): destroys the six strings at the offsets of the class record |
| 0x0043FE40 | `std::_List_base<NPlayerGui::CScreenMessage>::clear` | STLport 4.6 _List_base::clear; its only callers are ~CPlayerGui 0x0043A570 for the member ScreenMessages, and the two destructors 0x00440650 and 0x00440D40 of that list |
| 0x004404B0 | `std::_Destroy<CSubtitleRenderer::CSetTextInfo>` | two PDBs; same body as the landed ~CSetTextInfo 0x0043E3D0 at a higher address |
| 0x00440650 | `std::_List_base<NPlayerGui::CScreenMessage>::~_List_base` | STLport 4.6; lower address of the pair 0x00440650 / 0x00440D40 over the clear 0x0043FE40 |
| 0x00440D40 | `std::list<NPlayerGui::CScreenMessage>::~list` | two PDBs (player_gui.obj); higher address of the pair 0x00440650 / 0x00440D40 |
| 0x00470A28 | `std::vector<std::pair<unsigned_long,CDefString>>::resize` | caller 0x0047042A binds it; erase and _M_fill_insert of the same vector are its callees |
| 0x00475E92 | `std::vector<C2DVector>::resize` | callers 0x00475DFA and 0x00AE7B10 bind it; _M_fill_insert of the same vector is its callee |
| 0x00591F62 | `std::pair<CCharString,CCharString>::~pair` | three PDBs (tc_inventory.obj) |
| 0x00592701 | `std::pair<CCharString,CCharString>::scalar deleting destructor` | two PDBs; calls ~pair 0x00591F62 and operator delete |
| 0x00593764 | `std::_List_base<std::pair<CCharString,CCharString>>::clear` | caller 0x00593B03 (~_List_base) binds it; destroys each value with ~pair 0x00591F62 |
| 0x00656F6D | `std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter>>::resize` | caller 0x00657037, resize(n) of the same vector, binds it |
| 0x006D5AC0 | `CThingAICreature::InitCreaturePosition` | three PDBs; source lines thing_creature_ai.cpp 227-229; forwards to CAIBrain::InitCreaturePosition 0x0088BBB0 |
| 0x0070B8A0 | `std::_List_base<CAnimSet>::clear` | bound under this name by ~CAnimateThing 0x0070BA90 and by 0x0070E710 and 0x0070E8B0 |
| 0x0070D510 | `CAnimateThing::ClearCombinationAnims` | three PDBs; source lines animate_thing.cpp 685-688 |
| 0x0073CF70 | `NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData::~CIcicleData` | two PDBs; the only class of the unit with exactly two counted pointers, at 0 and 8 |
| 0x0073DEC0 | `std::_Destroy<NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData>` | two PDBs; same body as ~CIcicleData 0x0073CF70 at a higher address |
| 0x0076D7B0 | `std::list<CIntelligentPointer<CThing_const>>::remove` | three PDBs; called by CTCEnemy::RemoveAllyThing and RemoveEnemyThing |
| 0x0078DF30 | `CTCDivineWrath::PerCreatureInfo::~PerCreatureInfo` | two PDBs (tc_divine_wrath.obj); pointers at 0 and 0xc |
| 0x007936C0 | `CTCUnholyPower::PerCreatureInfo::~PerCreatureInfo` | two PDBs (tc_unholy_power.obj); pointers at 0 and 0xc |
| 0x007CBC20 | `std::_List_base<std::pair<CIntelligentPointer<CThingObject>,bool>>::~_List_base` | STLport 4.6; lower address of the pair 0x007CBC20 / 0x007CBC80 over the clear 0x007CBB80 |
| 0x007CBC80 | `std::list<std::pair<CIntelligentPointer<CThingObject>,bool>>::~list` | two PDBs; higher address of the pair 0x007CBC20 / 0x007CBC80 |
| 0x008FCF30 | `CAIStateGroupBase::UpdateMain` | three PDBs; source lines ai_state_group.cpp 55-62 |
| 0x009AA880 | `std::_Rb_tree<CWideString,CWideString,std::_Identity<CWideString>,std::less<CWideString>,std::allocator<CWideString>>::_M_erase` | called by ~CBankFileManager 0x009A7B70 for the member CreatedRetailBanks, set<CWideString> |
| 0x009AAD20 | `std::_Rb_tree<CWideString,CWideString,std::_Identity<CWideString>,std::less<CWideString>,std::allocator<CWideString>>::clear` | STLport 4.6 _tree.h clear over _M_erase 0x009AA880; no code of Fable.exe clears that set |
| 0x009AB7C0 | `std::_Rb_tree<CWideString,CWideString,std::_Identity<CWideString>,std::less<CWideString>,std::allocator<CWideString>>::~_Rb_tree` | STLport 4.6; lower address of the pair 0x009AB7C0 / 0x009AC3C0 |
| 0x009AC3C0 | `std::set<CWideString>::~set` | two PDBs; higher address of the pair 0x009AB7C0 / 0x009AC3C0 |
| 0x009D31B0 | `std::multimap<CCharString,unsigned_long>::clear` | two PDBs have the clear of the tree of this multimap (CBankFile::FilenameIndices) in lib_bank_file.obj; the clear of the tree of Fable.exe is 0x005795C3 |
| 0x00A98600 | `std::vector<CCountedPointer<C3DClothPrimitive>>::resize` | three PDBs; calls resize(n, value) 0x00A98540 of the same vector |
| 0x00B840A0 | `std::vector<CCountedPointer<CParticleSimulation>>::resize` | three PDBs; calls resize(n, value) 0x00B83FC0 of the same vector |
| 0x00C1D4E0 | `CMatrix3x4::NormaliseAxes` | descriptive: normalises the three axes of the libpk matrix, one call of 0x00C258D0 for each |
| 0x00C258D0 | `CVector3::GetMagnitudeAndNormalise` | descriptive class: libpk stands in no PDB; member name as C3DVector has it; the body tests for zero first |
| 0x00F34C50 | `std::vector<CArenaRoundDef>::resize` | callers 0x00F34BF0 (resize(n)), 0x00F35170 and 0x00F2D6E0 bind it |
| 0x00F35450 | `std::vector<CHeroSoulsRoundDef>::resize` | callers 0x00F353F0 (resize(n)), 0x00F35970 and 0x00F2D6E0 bind it |

- All 38 rows are equal to Fable.exe.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 38 OK.
- Access letters (`access_def.py`): 38 of 38 objects, no name with another letter.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code: 68 functions, none differs. Used copies that differ from their home: 0 in total, 0 new.
- Header readers with the switches off, sources and tests: 4,327 rows can reach one of the seven headers by their source or their test. The text after the preprocessor is the same before and after for all of them but 0x008DF3A0, which is in the kit. They were not compiled.
- Checks before the gate, with the kit applied at 7018e0d698: pre-check PASS; step 4: 38 of 38 rows; step 4c: 117 references, 0 BAD, 1 calls whose name is not that of the home (listed at the top); step 4d: 38 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 38 rows, 0 not PASS. Each of the 38 rows has a new test that links the row's own object.
  - 84 deliberate errors, each in a copy of an object: 82 tests failed. The other two are the shift count of `shr eax,0x1f` in 0x00F34C50 and 0x00F35450, at +0x54 of each: part of a division that rounds a negative number of bytes; the number of elements is never negative, so the sign bit it adds is 0 and the count does not matter.
  - All tests were run once more with every freed block filled with 0xDD: all pass.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked, and open work

- What nobody calls stays unused: 0x00403510, 0x00440650, 0x00440D40, 0x004404B0, 0x00592701, 0x0073CF70, 0x0073DEC0, 0x0078DF30, 0x007936C0, 0x007CBC20, 0x007CBC80, 0x009AAD20, 0x009AB7C0, 0x009AC3C0, 0x009D31B0, 0x00A98600 and 0x00C1D4E0 have no reference in Fable.exe, so no caller confirms them.
- 0x0065A852 declares `RemoveEnemyThing` with a pointer to a non-const `CThing`; the PDBs have `const`.
- 0x009AC870 has made-up names for the deleting destructor of `CBankFileManager` and for the destructor it calls, 0x009A7B70.
- 0x0070B8F0, 0x0070B990, 0x0070B9B0, 0x0070B9E0, 0x0070BA00 and 0x0070EC30 call 0x0070B8A0 by names of their own; the comment of 0x0070B9B0 still says `ClearQueues`.
- 0x00C256A0, 0x00C25860 and 0x00C25970, beside 0x00C258D0, are landed on `C3DVector` and may belong to `CVector3` too.
- 0x006568F2 (`_M_fill_insert`, called by 0x00656F6D) stands in its own file under a spelling without the allocator, `vector<T>` instead of `vector<T, allocator<T> >`. This kit uses the full spelling; the home row is not in the kit.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. Nothing in the objects refers to them.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?resize@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEXI@Z` | 0x00AE7B10 | 1: 0x00475DFA | none |

## Unused copies: what was tried

Cures tried for 0x009D31B0 0x005795C3: clear of the tree declared only: the row jumps to it and has 5 bytes instead of 51; the row compiled for size: 5 bytes instead of 51; a specialisation of the clear with the text of the library and compiled for size: row and copy are equal, but it is library text by hand for a copy that nothing uses, so it was left out.
Cures tried for 0x0076D7B0 0x006550E2: erase declared only: the row calls it and has 79 bytes instead of 87; the row compiled for size: 66 bytes instead of 87; a specialisation of erase with the text of the library and compiled for size: row and copy are equal, but it is library text by hand for a copy that nothing uses, so it was left out.

## Landing
- Queue subject: `land: 33 functions that shared a made-up name get their own, on the shared headers (C_SHARED_1)`
- Body: `Names such as Pair::Destroy or Dest_val stood on several functions with different code. 33 functions get their own names, 17 of them from the PDB files, 14 from STLport and two descriptive ones for libpk; 38 rows change. No row's own function changes a byte.`
- Landing switch: `SHIP_UNUSED_OK=1`, for the six unused copies outside the kit (top of this file); `logs/OUTSIDE_COPIES.txt` is the gate's list of them.
