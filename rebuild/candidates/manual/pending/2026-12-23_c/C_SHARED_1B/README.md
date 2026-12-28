# C_SHARED_1B: deleting destructors, tree distances and std::find get their own names

Account C kit (second builder machine). 44 changed rows, two changed headers, no new header, no new row. Built with `respell_batch.py prep / build` at 46ea2dce9f, gated at 4fe8cbe196. Second part of the list `SHARED_NAMES.tsv` (one name on several functions with different code); C_SHARED_1 was the first.

**On top: what needs reading**

- **31 functions change their name.** `HAND.tsv` in `logs/` has old and new; section 2 has the evidence of each. The other rows had their right name: 0x0052D900, 0x0052D940, 0x0055BD50 and 0x005B43A2 call functions of this kit, and eight rows are here because of their copies (next point).
- **Eight rows come in because their copies differ from homes of this kit** (gate step 6b, used copies; their names do not change):
  - 0x0058119B, 0x005B2779, 0x005B27D6, 0x005BBB34, 0x005CC31B, 0x005D8730, `erase(const key_type&)` of six trees, used a `__distance` of their own shape, 33 bytes. They come from STLport's text in `fable_map.h` and `fable_containers.h` now: 73 bytes, equal, and `__distance` and `distance` are equal to their homes.
  - 0x005AECC0 `CTCInventoryTrade::SellItem` had two hand-written specialisations of `__distance`, strong functions under the name of 0x005B155A and its twin. Both are gone, and the row uses STLport's own text. With them away `#pragma optimize("y", off)` had to go too: it gave the two copies a frame pointer, 37 bytes instead of 35. The row's own function stays equal, 2,446 bytes, and no `inline` is needed.
  - 0x005CD074 `CTCInventoryStats::ConstructScreen` used a deleting destructor of `CAction` that destroys only the list. It stands on the shared headers now, no class of its own is left: `CAction` with its destructor 0x0053FD00, `CComponent` with `AddAction` (slot 66) and `AddActionOnBack` (slot 68) in place of two made-up names. 562 bytes, equal; every copy equals its home, and the class tables of `CActionParam` and `CActionParamState`, wrong at HEAD, are right. The switch `.._LIST_PUSHBACK_NOINLINE` is gone.
- **One name in this kit has no home: the deleting destructor of `CAction` in 0x005CD074.** Its function is 0x00428D39, which stands under another name and waits for a later kit (section 3). At HEAD the row's `CCountedPointer<CAction>::DeleteData` called a copy that did something else, 31 bytes. Now `DeleteData` calls `~CAction` itself, as 0x00429F43 does; the copy of the deleting destructor is equal to 0x00428D39, 28 bytes, and nothing in the object uses it. No other row of the kit uses it either, and none uses the deleting destructor of `list<long>`.
- **0x0055BD50 loses an invented member.** The landed `CHoverable::IgnoreEvent` called a `StopHovering` that nobody has. The debug build shows the real one, `SetWasHovered(bool)` (`ui_hoverable.cpp` 142-150 in FableWin.pdb, protected in Ego_r.pdb): it sets the flag, calls `RemoveFromHoveredList`, and puts the component on the list when the flag is true. With that body the function is equal.
- **The iterator of an STLport set is the const one of its tree.** 0x0052DEC0, 0x0052D900, 0x0052D940, 0x0055BD50 and 0x0052E0A0 had an iterator with one template argument, which STLport does not have. 0x0052E0A0 is equal only with the const traits: 31 bytes, with the others 39.
- **0x004133A0, the deleting destructor of `CCharString`, keeps its name; only its source changes.** `self_symbols.tsv` has `??_GCCharString@@QAEPAXI@Z` at HEAD (FableWin.pdb, Ego_d.pdb), but the source still wrote the shared wrong name `CLandscapeBackgroundPatch_vector_deleting_destructor`. When this kit takes that name from its last address, the source would have been left with a name that no address has. Now it uses the real `CCharString`. Nothing in Fable.exe refers to the function. Twenty-one others have the same code with the same callee: deleting destructors of classes that start with one string. The place decides, as at HEAD: it stands between the first functions of `CGame` (0x00413200) and those of the console (0x00413480), in no class of its own.
- **Four rows of libpk come from the function that deletes the element.** `~CLoadLog` 0x00C30940 deletes every `CLoadMessage` of its list and `~CSegmentFile` 0x00C2DBE0 every `CSegment`. Both expand the delete, and their objects hold the destructor and the deleting destructor of the element, equal to Fable.exe: 0x00C309E0, 0x00C30A90, 0x00C2D9B0, 0x00C2DCA0 are thin rows of them now. The two files do not change. `SSegment` in the landed 0x00C2D9B0 was a second model of the shared `CSegment` (`libpk/CSegmentFile.h`).
- **Five more thin rows,** each of the constructor or factory that stores the class table: 0x00C55660 (of 0x00C555E0), 0x00C6E1D0 (0x00C6D9D0), 0x00C6ECB0 (0x00C6E760), 0x00EA5130 (0x00EA4FF0), 0x00ECCA10 (0x00ECC960). Seven of the nine thin rows take the compiler flags of their unit (`CATALOG_EDITS.tsv`).
- **One of these objects needs a word about its class table:**
  - 0x00C55660: slot 0 of the table of `CSalSw3DVoice` is a weak reference to the vector deleting destructor, whose stand-in is this function. In a link the landed 0x00C3F0B0 defines the vector form and takes the slot, as in Fable.exe.
- **0x005B43A2 `CTCInventoryClothing::AddClothingToThing` loses its four wrong used copies.** Its lookups of definitions had made-up bodies; the definition classes and the bodies are the shared ones now, as in the landed 0x005B8743. `CVectorMap::LowerBound` takes the landed switch `.._LOWERBOUND_SPEED_OWNER`. `std::vector<EClothingSuitPart>` and `std::find` replace a local vector class. 945 bytes, equal.

  | Home | Function | Copy at HEAD | Now |
  |---|---|---|---|
  | 0x005935C4 | `CDefClassBase::GetSubDef<CHeroSuitDef>` | 24 bytes, another function | equal |
  | 0x0057FF92 | `CDefClassBase::GetSubDef<CAppearanceModifierDef>` | 24 bytes, another function | equal |
  | 0x0042AF3C | `CDefinitionManager::GetDef<CThingBaseDef>` | 24 bytes, another function | equal |
  | 0x0040F020 | `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` | 61 bytes, compiled for size | equal, 60 bytes |

  The three lookups stay strong specialisations in this file, as at HEAD, now with the text of the shared template:
  - The function needs their bodies in sight. Declared only it has 1,015 bytes instead of 945; with only the two `GetSubDef` bodies 995, with only the `GetDef` body 987, none equal. Written as `template <> bool ... const;` the declarations stop VC7.1 with an internal error.
  - `__declspec(noinline)`, which all three have at HEAD, is gone, and so is every `auto_inline` pragma: plain, without a flag, the function is equal.
  - **They define the three names a second time, beside the homes, exactly as at HEAD:** a link of this object with the three home objects reports LNK2005 for the same three names (`GetSubDef<CHeroSuitDef>`, `GetSubDef<CAppearanceModifierDef>`, `GetDef<CThingBaseDef>`) as a link with HEAD's object. It is an old debt, listed under open work. The kit neither adds one nor removes one (step 7b counts what is gained: 0). As ordinary template bodies they would be pick-any and meet other copies in fourteen landed rows (step 6b).
  `#pragma optimize("s", on)` stands below the includes now, as in the six `erase` rows: the headers' small inline functions are equal to their homes too, and no differing copy is left. The row keeps five local classes (section 3).
- **30 homes turn from strong to pick-any:** 0x004133A0, 0x004B7630, 0x004B8330, 0x0052E0A0, 0x00535320, 0x005790FC, 0x0057F906, 0x00580133, 0x005B155A, 0x005B157D, 0x005B1975, 0x005BA7F9, 0x005BA9F9, 0x005BAEAC, 0x005CBE5D, 0x005CBFC1, 0x005D8218, 0x005D847A, 0x00755C60, 0x007CA500, 0x00C2DCA0, 0x00C309E0, 0x00C30A90, 0x00C55660, 0x00C6E1D0, 0x00C6ECB0, 0x00CD2CCC, 0x00CDBD00, 0x00EA5130, 0x00ECCA10. They are members of templates, functions made from templates, deleting destructors and one compiler-generated destructor.
- **One of them needs a line in `HOME_CHANGE.tsv`:** 0x00C309E0 `~CLoadMessage`. The class declares no destructor, so it is the compiler's. In Fable.exe it stands behind the block of `~CLoadLog`'s file, 0x00C307E0 to 0x00C30940, between the two inline functions 0x00C309D0 and 0x00C309F0, and `~CLoadLog` has it expanded at 0x00C3097D. The object of `~CLoadLog` holds it as a pick-any function already. (0x00C2D9B0 `~CSegment` is pick-any at HEAD and needs no line.)
- **Six debt lines (`PK_DEBT.tsv`):** 0x0052D900, 0x0052D940, 0x0052DEC0, 0x0052E0A0, 0x00535320 and 0x0055BD50 expand `_Rb_global<bool>::_M_increment` and keep an unused copy of it, compiled for speed; its home 0x004292C0 is compiled for size. The landed 0x005331A0 has the identical copy.
- **No copy of `find` in the three callers.** 0x0052D900, 0x0052D940 and 0x0055BD50 expand it; their objects hold only `__find`, equal to 0x0052DEC0.
- **Two changed headers, each by a switch that is off by default:**
  - `CQuestManager.h`, `FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE`: the class `CObjective` with its three members and the enumeration, from Ego_r.pdb and FableWin.pdb.
  - `stlport/fable_algorithm.h`, `FABLE_RETAIL_STLP_FIND_INPUT_FORWARDER_EXPANDED`, inside the landed switch `.._FIND_INPUT_NOINLINE_FORWARDER`: the same two bodies, `find` and `__find`, without `__declspec(noinline)`.
- **No row needs a `__declspec(noinline)`.** Every switch that brings the keyword was tried without it (a copy of the header with the keyword taken out); the objects are the same, all sections and references compared.
  - The six rows of the event and component sets (0x0052D900, 0x0052D940, 0x0052DEC0, 0x0052E0A0, 0x00535320, 0x0055BD50) use the new nested switch: no keyword.
  - The five `distance` rows (0x00580133, 0x005B1975, 0x005BAEAC, 0x005CBFC1, 0x005D847A) use `FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE`, which has the bodies without the keyword.
  - 0x005BA7F9 keeps `FABLE_RETAIL_STLP_FIND_NOINLINE_BODY_FORWARDER`, because the shared header has this pair of bodies under no other switch. The row says that the keyword does nothing.
- **Descriptive lines (`DESCRIPTIVE.tsv`).** Four names rest on the place in the program: 0x004B7630, 0x004B8330, 0x00755C60, 0x007CA500. Their lines say what else has the same bytes.

## 1. What changes, and why

**Problem.** `GetCellBoundingBox`, `VecDel` or `CLandscapeBackgroundPatch_vector_deleting_destructor` stood on functions with different code, so a link would have joined them.

**Change.** Each function has its own name and comes from the shared headers. No row's own function changes a byte.

## 2. Evidence of the names

"Three PDBs" are Ego_r.pdb, FableWin.pdb and Ego_d.pdb; "two PDBs" are FableWin.pdb and Ego_d.pdb.

| Function | Name | Evidence |
|---|---|---|
| 0x004B7630 | `CQuestManager::CObjective::scalar deleting destructor` | descriptive by its place among the functions of CQuestManager; destroys the string at +0 |
| 0x004B8330 | `std::_Construct<CQuestManager::CObjective>` | descriptive by its place among the functions of CQuestManager; copies a wide string and two words |
| 0x0052DEC0 | `std::__find<std::set<NUISystem::EEvent>::iterator,NUISystem::EEvent>` | STLport 4.6; called by CObserver::IsObservingEvent and IgnoreEvent and by CHoverable::IgnoreEvent on EventsToObserve; the iterator of an STLport set is the const one |
| 0x0052E0A0 | `std::find<std::set<NUISystem::EEvent>::iterator,NUISystem::EEvent>` | STLport 4.6; its one callee is __find 0x0052DEC0 |
| 0x00535320 | `std::find<std::set<NUISystem::CComponent*>::iterator,NUISystem::CComponent*>` | STLport 4.6; its one callee is __find 0x00534F20, landed for this iterator |
| 0x005790FC | `std::uninitialized_fill_n<CTCInventoryExperience::ExperienceSpendInfo*,unsigned_int,CTCInventoryExperience::ExperienceSpendInfo>` | STLport 4.6; its one callee is __uninitialized_fill_n 0x00578C8D, landed for this element |
| 0x0057F906 | `std::__distance<std::_Rb_tree_iterator<std::pair<void*const,float>>>` | STLport 4.6; called by _Rb_tree::erase(key) 0x0058119B of map<void*,float>, which binds the name |
| 0x00580133 | `std::distance<std::_Rb_tree_iterator<std::pair<void*const,float>>>` | STLport 4.6; its one callee is __distance 0x0057F906, whose other caller is erase(key) 0x0058119B of map<void*,float> |
| 0x005B155A | `std::__distance<std::_Rb_tree_iterator<std::pair<NUISystem::CComponent*const,NUISystem::CList*>>>` | STLport 4.6; called by _Rb_tree::erase(key) 0x005B27D6 of map<NUISystem::CComponent*,NUISystem::CList*>, which binds the name |
| 0x005B157D | `std::pair<NUISystem::CComponent*const,std::pair<CWideString,long>>::scalar deleting destructor` | two PDBs; destroys the string at +4 |
| 0x005B1975 | `std::distance<std::_Rb_tree_iterator<std::pair<NUISystem::CComponent*const,NUISystem::CList*>>>` | STLport 4.6; its one callee is __distance 0x005B155A, whose other caller is erase(key) 0x005B27D6 of map<NUISystem::CComponent*,NUISystem::CList*> |
| 0x005BA7F9 | `std::find<EClothingSuitPart*,EClothingSuitPart>` | STLport 4.6; called by CTCInventoryClothing::AddClothingToThing 0x005B43A2, calls __find 0x005BA30D |
| 0x005BA9F9 | `std::__distance<std::_Rb_tree_iterator<EClothingSuitPart>>` | STLport 4.6; called by _Rb_tree::erase(key) 0x005BBB34 of set<EClothingSuitPart>, which binds the name |
| 0x005BAEAC | `std::distance<std::_Rb_tree_iterator<EClothingSuitPart>>` | STLport 4.6; its one callee is __distance 0x005BA9F9, whose other caller is erase(key) 0x005BBB34 of set<EClothingSuitPart> |
| 0x005CBE5D | `std::__distance<std::_Rb_tree_iterator<std::pair<NUISystem::CComponent*const,long>>>` | STLport 4.6; called by _Rb_tree::erase(key) 0x005CC31B of map<NUISystem::CComponent*,long>, which binds the name |
| 0x005CBFC1 | `std::distance<std::_Rb_tree_iterator<std::pair<NUISystem::CComponent*const,long>>>` | STLport 4.6; its one callee is __distance 0x005CBE5D, whose other caller is erase(key) 0x005CC31B of map<NUISystem::CComponent*,long> |
| 0x005D8218 | `std::__distance<std::_Rb_tree_iterator<std::pair<unsigned_long_const,long>>>` | STLport 4.6; called by _Rb_tree::erase(key) 0x005D8730 of map<unsigned long,long>, which binds the name |
| 0x005D847A | `std::distance<std::_Rb_tree_iterator<std::pair<unsigned_long_const,long>>>` | STLport 4.6; its one callee is __distance 0x005D8218, whose other caller is erase(key) 0x005D8730 of map<unsigned long,long> |
| 0x00755C60 | `std::_Construct<std::pair<CCharString_const,std::pair<long,long>>>` | descriptive by its place among the functions of map<CCharString,pair<long,long>>; copies a string and two words |
| 0x007CA500 | `std::pair<CIntelligentPointer<CThingObject>,bool>::scalar deleting destructor` | descriptive by its place among the functions of CTCHeroReceiveItems::Items; destroys the pointer at +0 |
| 0x00C2D9B0 | `CSegment::~CSegment` | descriptive (libpk stands in no PDB); the element that ~CSegmentFile 0x00C2DBE0 deletes, libpk/CSegmentFile.h; the name at +8 |
| 0x00C2DCA0 | `CSegment::scalar deleting destructor` | descriptive (libpk stands in no PDB); the element that ~CSegmentFile 0x00C2DBE0 deletes; calls ~CSegment 0x00C2D9B0 |
| 0x00C309E0 | `CLoadMessage::~CLoadMessage` | descriptive (libpk stands in no PDB); the element that ~CLoadLog 0x00C30940 deletes, libpk/CLoadMessageList.h; the text at +4 |
| 0x00C30A90 | `CLoadMessage::scalar deleting destructor` | descriptive (libpk stands in no PDB); the element that ~CLoadLog 0x00C30940 deletes; calls ~CLoadMessage 0x00C309E0 |
| 0x00C55660 | `CSalSw3DVoice::scalar deleting destructor` | GameCODA SDK class; calls ~CSalSw3DVoice 0x00C55130; slot 0 of the table holds the vector form 0x00C3F0B0 |
| 0x00C6E1D0 | `CSalRenderPan::scalar deleting destructor` | GameCODA SDK class; slot 0 of the table that the constructor 0x00C6D9D0 stores |
| 0x00C6ECB0 | `CSalRenderDisable::scalar deleting destructor` | GameCODA SDK class; slot 0 of the table that the constructor 0x00C6E760 stores |
| 0x00CD2CCC | `CScreenFilterSThingByPass::scalar deleting destructor` | two PDBs; calls ~CScriptThing 0x004AA840 |
| 0x00CDBD00 | `NScript::CQ_AmbushTradersScript::TeleportData::scalar deleting destructor` | two PDBs; calls ~TeleportData 0x00CDBC50 |
| 0x00EA5130 | `NScript::CV_LostTraderScript::CLostTraderBrother::scalar deleting destructor` | three PDBs; slot 0 of the class table that Alloc 0x00EA4FF0 stores |
| 0x00ECCA10 | `NScript::CV_SickChildScript::CTalkingTrader2::scalar deleting destructor` | three PDBs; slot 0 of the class table that Alloc 0x00ECC960 stores |

- All 44 rows are equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 44 OK.
- Access letters (`access_def.py`): 44 of 44 objects, no name with another letter.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code: 180 functions, none differs. Used copies that differ from their home: 0 in total, 0 new (at HEAD: 15 in eleven rows).
- Header readers with the switches off, sources and tests: 643 rows, compared at the base of the kit; none differs.
- Checks before the gate, with the kit applied at 46ea2dce9f: pre-check PASS; step 4: 44 of 44 rows; step 4c: 299 references, 0 BAD, 2 calls whose name is not that of the home, as at HEAD (section 3); step 4d: 44 rows, 0 differ; step 6b: exit code 0, 0 clashes, 10 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 44 rows, 0 not PASS. 43 rows have a new test that links the row's own object. 0x005AECC0 keeps its landed test, which holds the logic only: its own function, its class and its callees do not change.
  - 122 deliberate errors, each in a copy of an object: 108 tests failed. The other 14 stand in nine short functions of STLport (0x0052E0A0, 0x00535320, 0x005790FC, 0x00580133, 0x005B1975, 0x005BA7F9, 0x005BAEAC, 0x005CBFC1, 0x005D847A) and change nothing: the address of the tag, an empty object that no callee reads, and in five of them the size of an `add esp` that `leave` makes good.
  - All tests were run once more with every freed block filled with 0xDD: all pass.
  - The callees are stand-ins, so the tests say nothing about them.

**Every used copy that this kit calls wrong, checked against the calls of Fable.exe** (15 copies in eleven rows). The address was followed from the row's own function through the bytes of Fable.exe, call by call. All 14 that Fable.exe calls go to the home that the kit gives; the last one has no call of its own there.

| Copy at HEAD | In the rows | Fable.exe calls | Symbols of the name in the PDB files | Homes of the name |
|---|---|---|---|---|
| `std::__distance` for six tree iterators | 0x0058119B, 0x005B2779, 0x005B27D6, 0x005BBB34, 0x005CC31B, 0x005D8730 | 0x0057F906, 0x005B1AFD, 0x005B155A, 0x005BA9F9, 0x005CBE5D, 0x005D8218 | none; the PDB files use another library | one for each iterator type |
| `std::__find` over the event set | 0x0052D900, 0x0052D940, 0x0055BD50 | 0x0052DEC0 | none | one |
| `GetSubDef<CHeroSuitDef>` | 0x005B43A2 | 0x005935C4 | one | one |
| `GetSubDef<CAppearanceModifierDef>` | 0x005B43A2 | 0x0057FF92 | one | one |
| `GetDef<CThingBaseDef>` | 0x005B43A2 | 0x0042AF3C | three: by index, by name, by name and index | the call passes an index: 0x0042AF3C. By name: 0x00528760 |
| `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` | 0x005B43A2 | 0x0040F020 | two: const and not const | not const: 0x0040F020. Const: 0x004365B0 |
| `CCountedPointer<CAction>::DeleteData` | 0x005CD074 | 0x00429F43 | one | one |
| deleting destructor of `CAction` | 0x005CD074, inside its copy of `DeleteData` | no call: 0x00429F43 calls `~CAction` 0x0053FD00 and `operator delete` itself | one | 0x00428D39 (later kit); not used here any more |

## 3. Not checked, and open work

- 0x00C5EDF0, the deleting destructor of `CSalOutputKS`, was meant for this kit and waits for a later one. It would be a thin row of the constructor 0x00C5ED90, whose object writes the class table, and four slots of that table have rows under made-up names: 0x00C5E630, 0x00C5EAD0, 0x00C5E2A0 and 0x00C5ED80. Step 6 of the gate takes no new object with a wrong table.
- **The three definition lookups of 0x005B43A2 as pick-any functions** need the homes 0x005935C4, 0x0057FF92 and 0x0042AF3C and the rows that define the same names otherwise in one kit. `logs/DEFLOOKUP_ROWS.tsv` lists the 14 that the trial of step 6b named: 0x0057FF92 itself, and for `GetDef<CThingBaseDef>` 0x005D66BA, 0x00659164, 0x0071DA70, 0x007327F0, 0x00746860, 0x0076C8A0, 0x0076C9A0, 0x007744A0, 0x007B7B60, 0x007CBDC0, 0x00811470, 0x008115A0, 0x008ED1F0.
- 0x005B43A2 keeps five local classes that have a shared header today: `CThing`, `CTCBase`, `NInventory::CTCInventoryBase`, `CTCHeroAttachableAppearanceModifiers`, `CTCInventoryClothing`, and a local vector of its menu entries. With these from the headers too the function has 943 bytes instead of 945 (another choice of registers), and three declarations are in no shared header: `AddClothingToThing` itself, `RemoveAppearanceModifier` 0x00706370 and `RemoveAllAppearanceModifiers` 0x00706640. The landed name of the last one takes a `long`; Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `EHeroAttachableAppearanceModifierType` (`FINDINGS.tsv`).
- **99 landed rows outside the kit call four of its homes under stand-ins of their own.** 0x0042A34E `_Rebalance_for_erase`: 53 rows, six spellings; 0x004292C0 `_M_increment`: 39 rows, seven spellings; 0x0099B720, the copy constructor of `CWideString`: 5 rows; 0x004AA840, the destructor of `CScriptThing`: 2 rows. These are old debt: none of them uses a name that this kit takes away, and the four homes have their right name in the tables at HEAD already. In all 99 objects the stand-in is only declared, not defined. `logs/OPEN_CALLERS.tsv` has the addresses. They are for later kits of 15 to 30 rows, those of 0x0099B720 and 0x004AA840 first.
- Two calls use a stand-in for the callee, as at HEAD: 0x005AECC0 calls `_Rb_tree<..>::_M_find` 0x005B1A43 as a member template, and 0x005B43A2 calls the `erase` of its vector of menu entries, 0x005BAAE3, by the name of its local class.
- Ten rows write into `namespace std`: explicit instantiations of STLport's `distance` and `__distance`, with the type of the iterator as a typedef. No row writes library text itself.
- 0x00428D39, the deleting destructor of `CAction`, and 0x0053E880, that of `list<long>`, were meant for this kit and wait for a later one: 14 landed rows hold unused copies under these names that differ from them. In 12 of these rows the copy of the first one does not delete the parameters of the action, because their `CAction` declares no destructor.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. Nothing in the objects refers to them.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` | 0x004118C0 | 1: 0x005AECC0 | none |

## Landing
- Queue subject: `land: deleting destructors, tree distances and std::find get their own names (C_SHARED_1B)`
- Body: `Names such as GetCellBoundingBox stood on several functions with different code. 31 functions get their own names from the PDB files, STLport, the GameCODA SDK or their place; 44 rows change. CHoverable::IgnoreEvent loses an invented member. No row's own function changes a byte.`
