# C_R3PLAIN_2: 70 landed rows take the names of the PDBs and of STLport

Account C kit (builder CB4), built from the edits of reader R3 (sheet R3_PLAIN_2). Built at bd957490f2. Gated at 365040d1b7. No shared header changes.

**Problem.** The rows had stand-in names: `ListWrapper_00655eb4`, `CForwarder_005c1489`, `vfunc_61`, "copy of a string constructor". Callers and homes used different names for one address, so a link left the reference open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Nineteen rows go from a class of their own to the shared header**, with switches that exist already:

| Rows | Shared header |
|---|---|
| 0x0059310D | stlport/fable_containers.h |
| 0x0059AA43, 0x0059AAF9, 0x00654E46 | stlport/fable_deque.h |
| 0x00655516 | fable_string.h |
| 0x006D86D0 | stlport/fable_containers.h (`pair`) |
| 0x005C1140 | engine/CItem.h and stlport/fable_containers.h |
| 0x005C1153, 0x005C11FA | engine/CItem.h |
| 0x005C135E, 0x005C1489 | engine/NInventory_CTCInventoryBase.h and stlport/fable_containers.h |
| 0x005F9A29 | engine/CDefPointer.h and stlport/fable_containers.h |
| 0x006D4B40 | engine/CMemoryDataInputStream.h |
| 0x006D75C0, 0x006D7640, 0x006D7F20, 0x006D80E0 | stlport/fable_map.h (item 6) |
| 0x00758E00, 0x00758FC0 | engine/CWoundMorphs.h |

2. **Five names differ from the reader's sheet.**
- 0x0066124B is `std::__copy_aux`, 0x00661287 is `std::copy`, both from a `set<long>` range to a `back_insert_iterator<vector<long> >`. 0x0066124B had the name `ConstructString`. It takes the `__false_type` tag in edx, and 0x00661287 is its only caller. The only caller of 0x00661287 is `CTCVillage::OnSerialise` 0x0065CE9B, whose member `PlayersCrimes` is `set<long>` in Ego_r.pdb.
- 0x00655EB4 is `list<SDamageValue>::push_back`: it calls `insert` at `end()`. The name at HEAD said "push front".
- 0x0059AA43 `_M_create_nodes` is protected, because 0x0059AC9F calls it so.
- 0x005C1489 is `std::__copy_backward_ptrs`; 0x005C2831 and 0x005C1489 call the same 0x005C135E under one name now.

3. **Eight constructors of `CIntelligentPointer<T>` use engine/CIntelligentPointer.h.** The class table of each object had a wrong function in slot 0; now it names the deleting destructor, as retail's table does. The objects emit that function as a pick-any copy, and the class table uses it. Each copy has the bytes and the callees of its landed home:

| Constructor | Home of the copy | Copy against home |
|---|---|---|
| 0x0065E0F8 | 0x0065E117 | equal, 28 bytes |
| 0x0065E37E | 0x0065E3A3 | equal, 28 bytes |
| 0x006892A0 | 0x0048A4D0 | equal, 30 bytes |
| 0x006A6AB0 | 0x00526050 | equal, 30 bytes |
| 0x00701AB0 | 0x00701AD0 | equal, 30 bytes |
| 0x00717EB0 | 0x00718020 | equal, 30 bytes |
| 0x00718860 | 0x00718020 | equal, 30 bytes |
| 0x007189C0 | 0x007189E0 | equal, 30 bytes |

4. **Three rows without a new name cure a copy.** Under the right names of this kit's homes, three landed units held a used copy that differs. Their own functions do not change:

| Row | Change | Home | Before, and now |
|---|---|---|---|
| 0x0059B4FE | `_M_destroy_nodes` declared `extern template` | 0x0059AA64 | the copy had a frame pointer (35 bytes; retail's body has none, 33 bytes); no copy now, the unit calls the home |
| 0x0065BE6C | `_M_create_node` and `insert` declared `extern template` | 0x0065F37A, 0x0065FD39 | both copies had a frame pointer (36 and 38 bytes; retail's bodies have none, 33 and 37 bytes); no copy now, the unit calls the homes |
| 0x007658B0 | engine/CCountedPointer.h in place of a class of its own | 0x00764400, 0x00764640 | the copies called the deleter through a member pointer; neither differs from its home now |

5. **A data name.** 0x0073E1D0 names the empty string 0x0129AAF4 `CCharString::NullChar`, protected as in Ego_d.pdb.

6. **Two functions of an anonymous namespace get the full type of their map.** 0x006D75C0 `GetSoundCriteriaStringFromMap` and 0x006D7640 `PlayCombatMultiplierSound` had a `map` without `less` and `allocator`, so their names differed from both PDBs:
- `?GetSoundCriteriaStringFromMap@?A0x95990025@@YI_NABV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@JAAVCCharString@@@Z` (Ego_r.pdb 0x00588880, FableWin.pdb 0x01EED940)
- `?PlayCombatMultiplierSound@?A0x95990025@@YIXAAVCThing@@ABV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@J@Z` (Ego_r.pdb 0x00589100, FableWin.pdb 0x01EEDA70)

   The number after `?A0x` belongs to the source file, so it is another one here. 0x006D7F20 and 0x006D80E0 called 0x006D7640 as a global function with a class `CComboMultiplierSounds`; now they declare it inside `namespace { }`, with the map. The compiler makes such a name for each file, so a link cannot bind the calls between these rows; that is so in every landed row of that kind. The binding table held the old spelling of 0x006D75C0 under the number of an earlier build; that line goes too.

**Rows (70)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x00578F1A | `FableList_00578f1a::list::_M_create_node(FableList_00578f1a::SRecord0x1C const &)` | `std::list<CSliderAnimator>::_M_create_node(CSliderAnimator const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00579A4B | (caller) | own name unchanged; new callee names: 0x00578BDE | |
| 0x00592CCD | `List::clear_00592ccd(void)` | `std::_List_base<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>>::clear(void)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0059310D | (caller) | own name and callee names unchanged; shared header (item 1) | |
| 0x0059AA43 | `std::_Deque_base<NUISystem::CComponent *>::_M_create_nodes(NUISystem::CComponent ***, NUISystem::CComponent **` | `std::_Deque_base<NUISystem::CComponent *>::_M_create_nodes(NUISystem::CComponent ***, NUISystem::CComponent ***)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0059AA64 | `std::_Deque_base<NUISystem::CComponent *>::_M_destroy_nodes(NUISystem::CComponent ***, NUISystem::CComponent *` | `std::_Deque_base<NUISystem::CComponent *>::_M_destroy_nodes(NUISystem::CComponent ***, NUISystem::CComponent ***)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0059AAF9 | `std::_Deque_iterator<NUISystem::CComponent *>::_M_increment(void)` | `std::_Deque_iterator_base<NUISystem::CComponent *>::_M_increment(void)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0059AC9F | `std::_Deque_base<NUISystem::CComponent *>::_M_initialize_map(unsigned int)` | `std::_Deque_base<NUISystem::CComponent *>::_M_initialize_map(unsigned int)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0059B4FE | (caller) | own name and callee names unchanged; its copies are cured (item 4) | |
| 0x005C10F7 | (caller) | own name unchanged; new callee names: 0x005C0436 | |
| 0x005C1140 | `_FableUmove_005c1140@4` | `std::uninitialized_fill_n<NInventory::CItem *, unsigned int, NInventory::CItem>(NInventory::CItem *, unsigned int, NInventory::CItem const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x005C1153 | `std::__find_if<CItem const *, std::binder2nd<std::const_mem_fun1_ref_t<bool, CItem, long>>>(CItem const *, CIt` | `std::__find_if<NInventory::CItem const *, std::binder2nd<std::const_mem_fun1_ref_t<bool, NInventory::CItem, long>>>(NInventory::CItem const *, NInventory::CItem const *, std::binder2nd<std::const_mem_fun1_ref_t<bool, NInventory::CItem, long>>, random_access_iterator_tag)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x005C11FA | `std::__find_if<CItem *, std::binder2nd<std::const_mem_fun1_ref_t<bool, CItem, long>>>(CItem *, CItem *, std::b` | `std::__find_if<NInventory::CItem *, std::binder2nd<std::const_mem_fun1_ref_t<bool, NInventory::CItem, long>>>(NInventory::CItem *, NInventory::CItem *, std::binder2nd<std::const_mem_fun1_ref_t<bool, NInventory::CItem, long>>, random_access_iterator_tag)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x005C135E | `std::__copy_backward<CItem_Assignable *, CItem_Assignable *, int>(CItem_Assignable *, CItem_Assignable *, CIte` | `std::__copy_backward<NInventory::CItem *, NInventory::CItem *, int>(NInventory::CItem *, NInventory::CItem *, NInventory::CItem *, random_access_iterator_tag, int *)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x005C144A | (caller) | own name unchanged; new callee names: 0x005C0436 | |
| 0x005C1489 | `CForwarder_005c1489::Forward_CForwarder_005c1489(void *, void *)` | `std::__copy_backward_ptrs<NInventory::CItem *, NInventory::CItem *>(NInventory::CItem *, NInventory::CItem *, NInventory::CItem *, __false_type)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x005C2831 | (caller) | own name unchanged; new callee names: 0x005C135E | |
| 0x005CCBBD | `NInventory::CTCInventoryStats::GetHeroSexualityAsString(long)` | `CTCInventoryStats::GetHeroSexualityAsString(EHeroSexuality)` | Ego_r.pdb and FableWin.pdb |
| 0x005ED260 | `CClass_005ed260::vfunc_5(long *)` | `NCameraModes::CScriptModuleTavernGame::GetModuleFOV(float &) const` | Ego_r.pdb and FableWin.pdb |
| 0x005F911D | `CForwarder_005f911d::Forward_CForwarder_005f911d(void *, void *)` | `std::__copy_ptrs<std::pair<long, CDefPointer<CHeroAbilityDef const>> const *, std::pair<long, CDefPointer<CHeroAbilityDef const>> *>(std::pair<long, CDefPointer<CHeroAbilityDef const>> const *, std::pair<long, CDefPointer<CHeroAbilityDef const>> const *, std::pair<long, CDefPointer<CHeroAbilityDef const>> *, __false_type)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x005F9A29 | `_FableUmove_005f9a29@4` | `std::uninitialized_fill_n<std::pair<long, CDefPointer<CHeroAbilityDef const>> *, unsigned int, std::pair<long, CDefPointer<CHeroAbilityDef const>>>(std::pair<long, CDefPointer<CHeroAbilityDef const>> *, unsigned int, std::pair<long, CDefPointer<CHeroAbilityDef const>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0061A170 | `CTCInventoryQuests::vfunc_61(void)` | `CTCInventoryQuests::ProcessButtonYReleased(void)` | Ego_r.pdb and FableWin.pdb |
| 0x0061A1A0 | `CTCInventoryQuests::vfunc_71(void)` | `CTCInventoryQuests::IncrementQuestCardItemSelection(void)` | Ego_r.pdb and FableWin.pdb |
| 0x0061A1D0 | `CTCInventoryQuests::vfunc_72(void)` | `CTCInventoryQuests::DecrementQuestCardItemSelection(void)` | Ego_r.pdb and FableWin.pdb |
| 0x006253D0 | `std::vector<CQuestCardItem>::resize(unsigned int)` | `std::vector<CQuestCardItem>::resize(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x006400A0 | `CClass_006400a0::FreeSelf_006400a0(void)` | `CCountedPointer<NDisplayView::CViewBase>::DeleteData(void *)` | FableWin.pdb |
| 0x006400B0 | `CCountedPointer_006400a0::Reset(void *)` | `CCountedPointer<NDisplayView::CViewBase>::Reset(NDisplayView::CViewBase *)` | FableWin.pdb |
| 0x006472B2 | (caller) | own name unchanged; new callee names: 0x00655EB4 | |
| 0x00647319 | (caller) | own name unchanged; new callee names: 0x00655EEA | |
| 0x00654E46 | `std::_Deque_base<C2DVector>::_M_create_nodes(C2DVector **, C2DVector **)` | `std::_Deque_base<std::pair<CCharString, long>>::_M_create_nodes(std::pair<CCharString, long> **, std::pair<CCharString, long> **)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0065544C | `std::list<NPlayerGui::CDrawDamage::SDamageValue>::_M_create_node(NPlayerGui::CDrawDamage::SDamageValue const &` | `std::list<NPlayerGui::CDrawDamage::SDamageValue>::_M_create_node(NPlayerGui::CDrawDamage::SDamageValue const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00655516 | `std::_Deque_base<C2DVector>::_M_initialize_map(unsigned int)` | `std::_Deque_base<std::pair<CCharString, long>>::_M_initialize_map(unsigned int)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00655AF3 | `std_list_insert_node_before(InsertNode_00655af3 **, InsertNode_00655af3 *, unsigned long)` | `std::list<NPlayerGui::CDrawDamage::SDamageValue>::insert(std::_List_iterator<NPlayerGui::CDrawDamage::SDamageValue, _Nonconst_traits<NPlayerGui::CDrawDamage::SDamageValue>>, NPlayerGui::CDrawDamage::SDamageValue const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00655EB4 | `ListWrapper_00655eb4::ListPushFrontWrapper_00655eb4(unsigned long)` | `std::list<NPlayerGui::CDrawDamage::SDamageValue>::push_back(NPlayerGui::CDrawDamage::SDamageValue const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0065BE6C | (caller) | own name and callee names unchanged; its copies are cured (item 4) | |
| 0x0065CE9B | (caller) | own name unchanged; new callee names: 0x00661287 | |
| 0x0065E0F8 | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |
| 0x0065E37E | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |
| 0x0065EE50 | `CVillageTaskHorn_IsTaskAvailable(S *)` | `CVillageTaskHorn::IsTaskAvailable(void) const` | Ego_r.pdb and FableWin.pdb |
| 0x0065F37A | `CRetailList_node0x10::Buynode(CCountedPointer<CVillageTaskHorn> const &)` | `std::list<CCountedPointer<CVillageTaskHorn>>::_M_create_node(CCountedPointer<CVillageTaskHorn> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0065FD39 | `ListNode_InsertBefore_0065fd39(InsertNode_0065fd39 **, InsertNode_0065fd39 *, unsigned long)` | `std::list<CCountedPointer<CVillageTaskHorn>>::insert(std::_List_iterator<CCountedPointer<CVillageTaskHorn>, _Nonconst_traits<CCountedPointer<CVillageTaskHorn>>>, CCountedPointer<CVillageTaskHorn> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0065FECB | `CRetailList_CValue_0065d533::clear(void)` | `std::_List_base<CCountedPointer<CVillageTaskPickCrops>>::clear(void)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0066124B | `ConstructString(CWideString *, void *, long, long, long)` | `std::__copy_aux<std::_Rb_tree_iterator<long>, std::back_insert_iterator<std::vector<long>>>(std::_Rb_tree_iterator<long>, std::_Rb_tree_iterator<long>, std::back_insert_iterator<std::vector<long>>, __false_type)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00661287 | `std::copy(std::_Rb_tree_iterator<unsigned long>, std::_Rb_tree_iterator<unsigned long>, std::back_insert_itera` | `std::copy<std::_Rb_tree_iterator<long>, std::back_insert_iterator<std::vector<long>>>(std::_Rb_tree_iterator<long>, std::_Rb_tree_iterator<long>, std::back_insert_iterator<std::vector<long>>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0067B5B0 | `std::list<CReactionMatch *>::insert(std::_List_iterator<CReactionMatch *>, CReactionMatch *const &)` | `std::list<CReactionMatch *>::insert(std::_List_iterator<CReactionMatch *, _Nonconst_traits<CReactionMatch *>>, CReactionMatch *const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0067CFF0 | `std::list<CReactionMatch_*>::insert(std::_List_iterator<CReactionMatch_*>, std::_List_iterator<CReactionMatch_` | `std::list<CReactionMatch *>::insert(std::_List_iterator<CReactionMatch *, _Nonconst_traits<CReactionMatch *>>, std::_List_iterator<CReactionMatch *, std::_Const_traits<CReactionMatch *>>, std::_List_iterator<CReactionMatch *, std::_Const_traits<CReactionMatch *>>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0067E650 | `N0067e650::_Push_heap(N0067e650::CDegradableInfo *, int, int, N0067e650::CDegradableInfo, N0067e650::CIsHealth` | `std::__push_heap<CDegradableInfo *, int, CDegradableInfo, CDegradableDef::CIsHealth1GTHealth2>(CDegradableInfo *, int, int, CDegradableInfo, CDegradableDef::CIsHealth1GTHealth2)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0067F040 | `N0067f040::sort_heap<N0067f040::CDegradableInfo *, N0067f040::CDegradableDef::CIsHealth1GTHealth2>(N0067f040::` | `std::sort_heap<CDegradableInfo *, CDegradableDef::CIsHealth1GTHealth2>(CDegradableInfo *, CDegradableInfo *, CDegradableDef::CIsHealth1GTHealth2)` | FableWin.pdb |
| 0x006892A0 | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |
| 0x006A6AB0 | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |
| 0x006BAB80 | (caller) | own name unchanged; new callee names: 0x00514400 | |
| 0x006C2710 | (caller) | own name unchanged; new callee names: 0x006C2170, 0x006C2BA0 | |
| 0x006D3B90 | `CPersistTraits<std::pair<CCharString, long>>::TransferBinaryIn(CMemoryDataInputStream *, std::pair<CCharString` | `CPersistTraits<std::pair<CCharString, long>>::TransferBinaryIn(CMemoryDataInputStream &, std::pair<CCharString, long> &)` | Ego_r.pdb and FableWin.pdb |
| 0x006D4B40 | `GFSerialiseVectorBinaryIn<std::pair<CCharString, long>>(CMemoryDataInputStreamReader &, std::vector<std::pair<` | `GFSerialiseVectorBinaryIn<std::pair<CCharString, long>>(CMemoryDataInputStream &, std::vector<std::pair<CCharString, long>> &)` | Ego_r.pdb and FableWin.pdb |
| 0x006D75C0 | `(anonymous namespace)::GetSoundCriteriaStringFromMap(std::map<long, CDefString> const &, long, CCharString &)` | `(anonymous namespace)::GetSoundCriteriaStringFromMap(std::map<long, CDefString, std::less<long>> const &, long, CCharString &)` | Ego_r.pdb and FableWin.pdb |
| 0x006D86D0 | (caller) | own name unchanged; new callee names: 0x006DA140 | |
| 0x006F9640 | `NAnimationEvents::CManager::AnimHasExtraEvent(unsigned long, CCharString const &) const` | `NAnimationEvents::CManager::AnimHasExtraEvent(unsigned long, CCharString const &) const` | Ego_r.pdb and FableWin.pdb |
| 0x00701AB0 | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |
| 0x00717EB0 | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |
| 0x00718860 | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |
| 0x007189C0 | (caller) | own name and callee names unchanged; shared header and class table (item 3) | |
| 0x0073E1D0 | (caller) | own name unchanged; new callee names: 0x0129AAF4 | |
| 0x00758E00 | `std::__linear_insert(std::SKeyedRecord2C *, std::SKeyedRecord2C *, std::SKeyedRecord2C, std::CKeyCompareLess)` | `std::__linear_insert<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry>, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>>(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry>, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00758FC0 | `InsertionSort<Pair_00758fc0<int, Payload_00758fc0<10>>, Compare_00758fc0>(Pair_00758fc0<int, Payload_00758fc0<` | `std::__insertion_sort<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>>(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> *, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0075CDF0 | `CTCCameraPointScripted::vfunc_17(CCharString &) const` | `CTCCameraPointScripted::Validate(CCharString &) const` | Ego_r.pdb and FableWin.pdb |
| 0x00764400 | `@CCountedPtr_assign@12` | `CCountedPointer<NShape::CShape>::operator=(CCountedPointer<NShape::CShape> const &)` | FableWin.pdb |
| 0x007658B0 | (caller) | own name and callee names unchanged; its copies are cured (item 4) | |
| 0x006D7640 | `(anonymous namespace)::PlayCombatMultiplierSound(CThing &, std::map<long, CDefString> const &, long)` | `(anonymous namespace)::PlayCombatMultiplierSound(CThing &, std::map<long, CDefString, std::less<long>> const &, long)` | Ego_r.pdb and FableWin.pdb |
| 0x006D7F20 | (caller) | own name unchanged; new callee names: 0x006D7640 | |
| 0x006D80E0 | (caller) | own name unchanged; new callee names: 0x006D7640 | |

A name with "no PDB" is a function of STLport 4.6. The PDB builds use another STL, so the PDBs cannot list it. `DESCRIPTIVE.tsv` gives for each the element type and the caller that proves it. 0x00592CCD had a generated link-only name; its line goes, and the new one says what is known now.

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb: 27 of the 82 changes go from a name in no PDB to a PDB name, 55 take another name that stands in no PDB (nearly all are STLport functions; `DESCRIPTIVE.tsv` has the basis). No change leaves a PDB name.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. These differ from the PDB and stay, because the PDB builds use another STL and STLport 4.6 declares the function so: `allocator<T>::allocate(n, const void*)` 0x00578BDE and 0x005C0436; `vector<T>::erase` with plain pointers 0x006249E0 and 0x0059310D; `list<T>::push_back(const T&)` 0x00655EB4; `list<T>::erase` with STLport's iterator 0x00655EEA and 0x006C2BA0.

**Own functions.** All 70 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at abe803cb9c: pre-check PASS; step 4: 70 of 70 rows; step 4c: 256 references, 0 BAD, 3 stand-in names as at HEAD; step 4d: 70 rows, 0 differ; step 6b: exit code 0, 0 clashes, 8 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 69 OK, 1 BETTER. Behaviour tests, `logs/kit_tests.log`: 70 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. The pre-check showed lines where the prediction was wrong; each was corrected for the cause in this table, and for no other reason:

| Rows | Predicted | Now | Cause |
|---|---|---|---|
| 0x00578BDE 0x00578F1A 0x00592CCD 0x0059AA64 0x0059AC9F 0x005C1153 0x005C11FA 0x005C135E 0x0065544C 0x00655516 0x00655AF3 0x00655EB4 0x0065F37A 0x0065FD39 0x0065FECB 0x0066124B 0x00661287 0x0067B5B0 0x0067E650 0x00758FC0 | split_unknown->agree_std | split_unknown->agree_descriptive | the new name stands in no PDB; it has a line in `DESCRIPTIVE.tsv` or in the registry |
| 0x0059AA43 0x00654E46 | no line | agree_std->agree_descriptive | the new name stands in no PDB; it has a line in `DESCRIPTIVE.tsv` or in the registry |
| 0x005C1140 0x005C1489 0x005F911D 0x005F9A29 | standin->agree_std | standin->agree_descriptive | the new name stands in no PDB; it has a line in `DESCRIPTIVE.tsv` or in the registry |
| 0x006400B0 | no line | split_unknown->split_fixable | the own name is a PDB name; a caller outside the kit still has an old name: 0x00640050 |
| 0x0067CFF0 | no line | split_unknown->agree_descriptive | the new name stands in no PDB; it has a line in `DESCRIPTIVE.tsv` or in the registry |
| 0x006D75C0 | no line | agree_std->agree_pdb | one spelling is left, a PDB name |
| 0x006D7640 | no line | split_unknown->agree_pdb | one spelling is left, a PDB name |
| 0x006F9640 | no line | split_unknown->split_fixable | the own name is a PDB name; a caller outside the kit still has an old name: 0x006F9720 |
| 0x00758C50 | no line | split_unknown->agree_std | one spelling is left, an STLport or compiler-generated name |
| 0x00758E00 | no line | standin->agree_descriptive | the new name stands in no PDB; it has a line in `DESCRIPTIVE.tsv` or in the registry |

**Local models.** `local_models.py` says OK, with seven new local models, each in one file only:

| Row | Local model | Why no shared header |
|---|---|---|
| 0x005ED260 | `CScriptModuleTavernGame` | no header has the class |
| 0x00655516 | `std::pair` | the row defines `_Deque_base::_M_initialize_map` on a deque of its own, in which the iterator is `_Deque_iterator`; stlport/fable_deque.h keeps four calls out of line that retail expands (measured: 156 bytes instead of 150) |
| 0x0066124B | `__false_type`, `input_iterator_tag`, `back_insert_iterator`, `_Rb_tree_iterator` | in stlport/fable_containers.h `__copy_aux` is inline and `__cdecl`; retail has this instance out of line and `__fastcall`, and the row defines it so |
| 0x006C2710 | `CLevelLoader::CObject` | the row's `CLevelLoader` is a local class at HEAD already. engine/CLevelLoader.h has both classes; tried with its switches, the row does not compile: `CObject::Load` is private there and `CLevelLoader` is no friend (C2248). It needs one more opt-in in that header, so it is work for a header kit |

**Tests.** 0x005C1140 and 0x005F9A29 have new tests: each links the row's object with a recorder for the callee `__uninitialized_fill_n`. The two tests at HEAD could only call the row by its stand-in name, as a function of one argument; they checked that the callee gets the first argument and that the address of the tag object is not null. The new ones check both, and also that there is one call, that the count and the value reference arrive, that the tag is an object of its own, and that the callee's result comes back. They check no less. The other rows keep their landed tests.

**Not in this kit.** 0x005FB630, 0x005FB7E0, 0x0063D960, 0x0063DB30 and 0x0066E985 hold a second, strong body of a function whose home is another row. That is the state at HEAD and stays open work. 0x005DA7F0 `CTCWeapon::GetWeaponClass` stays out: under its name it meets a pick-any copy in 0x005DAA40, and nothing shows that retail has it inline (Ego_r.pdb and FableWin.pdb take both functions from tc_weapon.obj). 0x006A92B0 `CJoystick::CInitRumble::CInitRumble` follows in a later kit as a pick-any home. 0x006F9720 calls 0x006F9640 and 0x006F90D0 under names of its own; engine/NAnimationEvents_CManager.h does not declare the two private members. It did not bind them at HEAD either. It is a row of C_R3HDR_0. 0x00640050 `CDisplayViewManager::SetView` calls 0x006400B0 under a name of its own; engine/CDisplayViewManager.h does not declare `SetView`, and four callers follow with it, so it goes to a later header kit. 0x006D7F20, 0x006D80E0 and 0x006D86D0 call 0x006D73D0 `CTCHeroExperience::GetExperienceFallbackMultiplierForMultiplier` as a public member, which is the landed name of 0x006D73D0; the PDBs have it private (`ABEJJ@Z`). The home and its callers have to change together, so that stays open work too.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 12 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 9 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 3.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??$__copy@PAVCContextSensitiveItem@CTCInventory@@PAV12@H@std@@YIPAVCContextSensitiveItem@CTCInventory@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z` | 0x0059266B | 1: 0x0059310D | 0x0059310D |
| `?allocate@?$allocator@PAPAVCComponent@NUISystem@@@std@@QAEPAPAPAVCComponent@NUISystem@@IPBX@Z` | 0x0059A9E0 | 1: 0x0059AC9F | none |
| `??G?$_Deque_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@std@@QBEHABU01@@Z` | 0x0059AAE3 | 1: 0x0059B4FE | none |
| `??$__uninitialized_copy@PAVCItem@NInventory@@PAV12@@std@@YIPAVCItem@NInventory@@PAV12@00ABU__false_type@0@@Z` | 0x005C0DF0 | 1: 0x005C2831 | 0x005C2831 |
| `??0?$CCountedPointer@VCVillageTaskHorn@@@@QAE@ABV0@@Z` | 0x0065D89B | 1: 0x0065BE6C | 0x0065BE6C |
| `??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z` | 0x004A96F0 | 1: 0x0065BE6C | none |
| `??0CVillageTaskHorn@@QAE@AAVCThing@@@Z` | 0x0065EDBA | 1: 0x0065BE6C | 0x0065BE6C |
| `??RCIsHornTaskWithThisHorn@@QBE_NV?$CCountedPointer@VCVillageTaskHorn@@@@@Z` | 0x0065F116 | 1: 0x0065BE6C | 0x0065BE6C |
| `??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z` | 0x0048A4F0 | 1: 0x0065BE6C | 0x0065BE6C |
| `??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z` | 0x004A9710 | 1: 0x0065BE6C | 0x0065BE6C |
| `??_GCVillageTaskHorn@@UAEPAXI@Z` | 0x0065EDF0 | 1: 0x0065BE6C | 0x0065BE6C |
| `?LowerBound@?$CVectorMap@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@@QBEPBU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@ABK@Z` | 0x006FAF80 | 1: 0x006F9640 | 0x006F9640 |

## Landing

- Queue subject: `land: 70 rows take the PDB and STLport names of their functions (C_R3PLAIN_2)`
- Body: `Containers, sort helpers, quest and damage lists, camera and inventory functions had stand-in names, and callers used other names than the homes. They take the names of Ego_r.pdb and FableWin.pdb, or the STLport 4.6 name where the PDBs have no instance. Nineteen rows move to shared headers, eight smart-pointer constructors get retail's class table, and three units lose copies that differed. No shared header changes.`
