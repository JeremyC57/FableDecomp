# C_R3PLAIN_4: 54 landed rows take the names of the PDBs and of STLport

Account C kit (builder CB4), built from the edits of reader R3 (sheet R3_PLAIN_4). Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** The rows had stand-in names, or named their callees in a way of their own (`CMovieImpPointer`, `CRetailVector`, `SortEntries`). Callers and homes used different names for one address, so a link left the reference open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Rows that go from a class of their own to the shared header**, with switches that exist already:

| Rows | Shared header |
|---|---|
| 0x00686200 | engine/CPersistContext_TransferableComponent.h |
| 0x00680DC0, 0x006813A0 | engine/CVectorMap.h (`CKeyPairCompareLess`), stlport/fable_containers.h |
| 0x006FCE50, 0x006FD380 | engine/NAnimationEvents_CEvent.h, engine/CSmallVector.h, engine/CVectorMap.h |
| 0x007597C0 | engine/CWoundMorphs.h, engine/CVectorMap.h |
| 0x00ADC830, 0x00ADC950 | engine/CVertexGroupBlock.h, stlport/fable_containers.h |
| 0x00B44170 | stlport/fable_containers.h |
| 0x00BBD580 | engine/CEngineInternalPrimitiveParticleGroup.h |
| 0x00BDC150 | engine/CLandscapeBackgroundTreeNode.h |
| 0x00CBA190, 0x00CBA1F0, 0x00CBAC70, 0x00CBB4D0, 0x00CBD310 | engine/CCountedPointer.h |

2. **0x00686240 and 0x00686200 serialise `COpinionTransientOffset`, not `CAppearanceModifierGraphics::CEntry`.** The class table 0x0125BAB0 of the only caller 0x00686200 is `CPersistContext_TransferableComponent<COpinionTransientOffset>` (RTTI). The members take the names of Ego_r.pdb. The PDBs pass references, not pointers. 0x00686200 `TransferIn` is private virtual in both PDBs (`EAEX`); the name at HEAD said public.

3. **0x00AED290 and 0x00AEB000** are `GetParticleStats` of `NParticleEngine::CParticleEmitter` and `CParticleEmitterManager`, with a `CParticleStats&` (Ego_r.pdb and FableWin.pdb). The callee 0x00AF43B0 of 0x00AED290 takes the same form.

4. **0x00B25D00 `CEngine::OnPostDeviceReset`** called a free function `B_DoReset`. It calls the private member `SmartRestoreComponentVideoMemory` 0x00B24500 on the whole object now; two base classes give the 12-byte step from `this`.

5. **0x00C9CB60** is `LACING_ADJUST` of libvorbis 1.0.1, `lib/bitrate.c` (a static function in C; its eight callers are functions of that file). The name at HEAD was `Math_ComputeByteChunkCount`.

6. **0x01224C40** initialises `g_pszIndicatior` from `g_aszIndicator[0]` (DirectX SDK, DXUT `ImeUi.cpp`; the spelling is the SDK's). The landed rows 0x00CB2F80 and 0x00CB37A0 have the same names.

7. **0x00D37530 and 0x00E7E640** call `~CCountedPointer<CScriptGameResourceObjectMovieBase>` 0x006E7AB0 by its name, in place of a local class. `#pragma inline_depth(0)` stands around this one call, because retail calls the function here and does not expand it.

8. **A data name.** 0x00A44DF0 names the empty string 0x0129AAF4 `CCharString::NullChar`, protected as in Ego_d.pdb.

9. **0x00ADC830 and 0x00ADC950** have the same body. The order of the two in one object decides: the lower one is `~_List_base`, the higher one `~list`, as in 0x00442330 and 0x00443290.

10. **0x006A92B0 changes from a strong definition to a pick-any copy** (`HOME_CHANGE.tsv`). It is the constructor of `CJoystick::CInitRumble`; the name at HEAD was `CRecord_006a92b0`. Retail has it inline: Ego_r.pdb and FableWin.pdb take it from `thing_player_creature.obj`, while the other `CJoystick` functions come from `lib_joystick.obj`, and Fable.exe has it expanded at 0x007A8681 and 0x007B0F32. The source uses the body in engine/CJoystick.h (switch `FABLE_RETAIL_CJOYSTICK_INITRUMBLE_BODY_PASS26`). The landed units of 0x006AB0E0, 0x007A7D20, 0x007B0CD0 and 0x0087CA30 hold a pick-any copy each under the new name. All four are equal to Fable.exe's 39 bytes, and nothing in those units calls them.

11. **0x00BF6F80 `CLandscapeBackgroundTreeNode::BuildDefaultSection` takes four `long`**, as in Ego_r.pdb 0x00A3E650 and FableWin.pdb 0x02DE1590 (`QAEXJJJJ`). The name at HEAD had four `unsigned short`. The landed caller 0x00BDC180 calls it with `long` already. Its call of `CLandscapeBackgroundPatch::operator new` 0x00BE5BB0 takes the `CMovableResource*` of both PDBs and of the landed home.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. These differ from the PDB and stay, because the PDB builds use another STL and STLport 4.6 declares the function so: `vector<T>::resize(n, const T&)` 0x007595F0, 0x0075C040 and 0x00B44170; `vector<T>::erase` with plain pointers 0x00AE6A20; `CVectorMap::LowerBound`, which returns STLport's plain pointer, 0x00CBA190 and 0x00CBA1F0.

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No name of a PDB gives way to one that stands in none.

**Rows (54)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x00680700 | `std::__unguarded_insertion_sort_aux<std::pair<EReactionSpeechType, long> *, std::pair<EReactionSpeechType, lon` | `std::__unguarded_insertion_sort_aux<std::pair<EReactionSpeechType, long> *, std::pair<EReactionSpeechType, long>, CKeyPairCompareLess<EReactionSpeechType, long>>(std::pair<EReactionSpeechType, long> *, std::pair<EReactionSpeechType, long> *, std::pair<EReactionSpeechType, long> *, CKeyPairCompareLess<EReactionSpeechType, long>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00680DC0 | `InsertionSort_SElement8_00680dc0(SElement8 *, SElement8 *, SCompare)` | `std::__insertion_sort<std::pair<EReactionSpeechType, long> *, CKeyPairCompareLess<EReactionSpeechType, long>>(std::pair<EReactionSpeechType, long> *, std::pair<EReactionSpeechType, long> *, CKeyPairCompareLess<EReactionSpeechType, long>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x006813A0 | `Sort_SElement8_006813a0(SElement8 *, SElement8 *, SCompare)` | `std::sort<std::pair<EReactionSpeechType, long> *, CKeyPairCompareLess<EReactionSpeechType, long>>(std::pair<EReactionSpeechType, long> *, std::pair<EReactionSpeechType, long> *, CKeyPairCompareLess<EReactionSpeechType, long>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00686200 | `CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferIn(CPersistContext &, CStringParser &)` | `CPersistContext_TransferableComponent<COpinionTransientOffset>::TransferIn(CPersistContext &, CStringParser &)` | Ego_r.pdb and FableWin.pdb |
| 0x00686240 | `CPersistTraits<CAppearanceModifierGraphics::CEntry>::TransferIn(CPersistContext *, CStringParser *, CAppearanc` | `CPersistTraits<COpinionTransientOffset>::TransferIn(CPersistContext &, CStringParser &, COpinionTransientOffset &)` | Ego_r.pdb and FableWin.pdb |
| 0x006A92B0 | `CRecord_006a92b0::CRecord_006a92b0(long, long, long, long, unsigned char)` | `CJoystick::CInitRumble::CInitRumble(float, float, float, float, bool)` | Ego_r.pdb and FableWin.pdb |
| 0x006FCB30 | `__insertion_sort(pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, pair<unsigned long, CSmall` | `std::__insertion_sort<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>>>(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x006FCE50 | `FinalInsertionSort_SElement12_006fce50(SElement12 *, SElement12 *, SCompare)` | `std::__final_insertion_sort<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>>>(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x006FD380 | `Sort_SElement12_006fd380(SElement12 *, SElement12 *, SCompare)` | `std::sort<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>>>(std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00757870 | (caller) | own name unchanged; new callee names: 0x007597C0 | |
| 0x00757930 | (caller) | own name unchanged; new callee names: 0x007597C0 | |
| 0x00757990 | (caller) | own name unchanged; new callee names: 0x007595F0, 0x007597C0 | |
| 0x007597C0 | `Sort_SElement44_007597c0(SElement44 *, SElement44 *, SCompare)` | `std::sort<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>>(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> *, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00A44DF0 | (caller) | own name unchanged; new callee names: 0x0129AAF4 | |
| 0x00A82AC0 | `std::__copy_ptrs<std::list<C2DLineF> const *, std::list<C2DLineF> *>(std::list<C2DLineF> const *, std::list<C2` | `std::__copy_ptrs<std::list<C2DLineF> const *, std::list<C2DLineF> *>(std::list<C2DLineF> const *, std::list<C2DLineF> const *, std::list<C2DLineF> *, __false_type)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00A8EA70 | `CStaticBlock::LoadBinary(CMemoryDataInputStream *)` | `N3DPrimitive::CStaticBlock::LoadBinary(CMemoryDataInputStream &)` | Ego_r.pdb and FableWin.pdb |
| 0x00AD84D0 | (caller) | own name unchanged; new callee names: 0x00AD3FB0 | |
| 0x00AD9720 | (caller) | own name unchanged; new callee names: 0x00ADCE60 | |
| 0x00ADC3B0 | (caller) | own name unchanged; new callee names: 0x00A96E40 | |
| 0x00ADC440 | (caller) | own name unchanged; new callee names: 0x00A96E40 | |
| 0x00ADC830 | `std::list_T_00adc830::~list_T_00adc830(void)` | `std::_List_base<CVertexGroupBlock>::~_List_base<CVertexGroupBlock>(void)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00ADC950 | `std::list_T_00adc950::~list_T_00adc950(void)` | `std::list<CVertexGroupBlock>::~list<CVertexGroupBlock>(void)` | FableWin.pdb |
| 0x00ADCB90 | (caller) | own name unchanged; new callee names: none | |
| 0x00ADCE60 | (caller) | own name unchanged; new callee names: 0x00A96E40 | |
| 0x00AE7D10 | `std::vector<std::pair<CCharString, unsigned long>>::resize(unsigned int)` | `std::vector<std::pair<CCharString, unsigned long>>::resize(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x00AEB000 | `CParticleEmitterManager::GetParticleStats(CParticleStats *)` | `NParticleEngine::CParticleEmitterManager::GetParticleStats(NParticleEngine::CParticleStats &)` | Ego_r.pdb and FableWin.pdb |
| 0x00AED1E0 | (caller) | own name unchanged; new callee names: 0x00AF58D0 | |
| 0x00AED290 | `CParticleEmitter::GetParticleStats(CParticleStats *)` | `NParticleEngine::CParticleEmitter::GetParticleStats(NParticleEngine::CParticleStats &)` | Ego_r.pdb and FableWin.pdb |
| 0x00AEE240 | (caller) | own name unchanged; new callee names: 0x00AF4010 | |
| 0x00AEE9F0 | (caller) | own name unchanged; new callee names: 0x00AF59A0 | |
| 0x00AF3FB0 | `CParticleSystem::GetBoundingSphereWorldSpace(C3DBoundingSphere *, float, CParticleUpdateParameters *)` | `NParticleEngine::CParticleSystem::GetBoundingSphereWorldSpace(C3DBoundingSphere &, float, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> const &)` | Ego_r.pdb and FableWin.pdb |
| 0x00AF4010 | `CParticleSystem::Initialise(CIEngine *, CParticleUpdateParameters *, CEnginePrimitiveHandle *)` | `NParticleEngine::CParticleSystem::Initialise(CIEngine *, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> const &, CEnginePrimitiveHandle &)` | Ego_r.pdb and FableWin.pdb |
| 0x00AF40B0 | `CParticleSystem::PreparePrimitives(float, CEnginePrimitivePrepareInfo *, CEnginePrimitiveHandle *)` | `NParticleEngine::CParticleSystem::PreparePrimitives(float, CEnginePrimitivePrepareInfo const &, CEnginePrimitiveHandle &)` | Ego_r.pdb and FableWin.pdb |
| 0x00AF4EE0 | (caller) | own name unchanged; new callee names: 0x00AF7A10 | |
| 0x00B18110 | (caller) | own name unchanged; new callee names: 0x0075C040 | |
| 0x00B25D00 | (caller) | own name unchanged; new callee names: 0x00B24500 | |
| 0x00B44170 | `CRetailVector_00b44170::Resize_CRetailVector_00b44170(unsigned long, long const &)` | `std::vector<CEngineMap *>::resize(unsigned int, CEngineMap *const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00B99710 | `CEnginePrimitiveManagerRepeatedStaticMeshes::ClipSubSections(NEnginePrimitiveManagerRepeatedStaticMeshes::CSub` | `CEnginePrimitiveManagerRepeatedStaticMeshes::ClipSubSections(NEnginePrimitiveManagerRepeatedStaticMeshes::CSubsectionElement const *, unsigned long, float, bool, CEnginePrimitiveManagerRepeatedStaticMeshes::CClipListElement *&)` | Ego_r.pdb and FableWin.pdb |
| 0x00BBD580 | `std::uninitialized_fill_n<SPairByteLong *, unsigned int, SPairByteLong>(SPairByteLong *, unsigned int, SPairBy` | `std::uninitialized_fill_n<CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator *, unsigned int, CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator>(CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator *, unsigned int, CEngineInternalPrimitiveParticleGroup::CPrimitiveIterator const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00BDC150 | (caller) | own name unchanged; new callee names: 0x00BF6D50 | |
| 0x00BF6F80 | `CLandscapeBackgroundTreeNode::BuildDefaultSection(unsigned short, unsigned short, unsigned short, unsigned sho` | `CLandscapeBackgroundTreeNode::BuildDefaultSection(long, long, long, long)` | Ego_r.pdb and FableWin.pdb |
| 0x00C942B0 | (caller) | own name unchanged; new callee names: 0x013A3948 | |
| 0x00C9CB60 | `Math_ComputeByteChunkCount(int)` | `@LACING_ADJUST@4` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00CB72A0 | (caller) | own name unchanged; new callee names: 0x00CB7210 | |
| 0x00CBA190 | `CVectorMap<CCharString, CScriptBindingPtr, CCompareString<CScriptBindingPtr>>::LowerBound(CCharString const &)` | `CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<CCountedPointer<CEntityScriptBindingBase>>>::LowerBound(CCharString const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00CBA1F0 | `CVectorMap<CCharString, CScriptBindingPtr, CCompareString<CScriptBindingPtr>>::LowerBound(CCharString const &)` | `CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<CCountedPointer<CEntityScriptBindingBase>>>::LowerBound(CCharString const &) const` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00CBAC70 | `N00cbac70::__push_heap<N00cbac70::Element, N00cbac70::CCompareString>(N00cbac70::Element *, int, int, N00cbac7` | `std::__push_heap<std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>> *, int, std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>>, CCompareString<CCountedPointer<CEntityScriptBindingBase>>>(std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>> *, int, int, std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>>, CCompareString<CCountedPointer<CEntityScriptBindingBase>>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00CBB4D0 | `N00cbb4d0::__adjust_heap<N00cbb4d0::Element, N00cbb4d0::CCompareString>(N00cbb4d0::Element *, int, int, N00cbb` | `std::__adjust_heap<std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>> *, int, std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>>, CCompareString<CCountedPointer<CEntityScriptBindingBase>>>(std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>> *, int, int, std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>>, CCompareString<CCountedPointer<CEntityScriptBindingBase>>)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00CBD310 | `CScriptThingVector::push_back(CScriptThing const &)` | `std::vector<std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>>>::push_back(std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00D37530 | (caller) | own name unchanged; new callee names: 0x006E7AB0 | |
| 0x00DC0830 | (caller) | own name unchanged; new callee names: 0x00CBED82 | |
| 0x00E54C50 | (caller) | own name unchanged; new callee names: 0x00432EE9 | |
| 0x00E7E640 | (caller) | own name unchanged; new callee names: 0x006E7AB0 | |
| 0x01224C40 | (caller) | own name unchanged; new callee names: 0x013AC74C, 0x0143E8C0 | |

A name with "no PDB" is a function of STLport 4.6 or of libvorbis. The PDB builds use another STL, so the PDBs cannot list it. `DESCRIPTIVE.tsv` gives for each the element type and the caller that proves it.

**Own functions.** All 54 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Local models.** `local_models.py` stops at none. These models are new or renamed, each in one file only:

| Row | Local model | Why no shared header |
|---|---|---|
| 0x00757990 | `pair`, `vector`, `CKeyPairCompareLess` | the row had the same model under other names; it takes the template names of its callee |
| 0x00686240 | `COpinionTransientOffset` | engine/CTCCreatureOpinionOfHero.h has the class only inside the switch for the whole component, and the row did not build with that switch next to its own `CCharString` and `CStringParser`; the model has the members of that header |
| 0x00A8EA70 | `N3DPrimitive` | the PDBs' scope of `CStaticBlock`; no shared header has it |
| 0x00AF4EE0 | `CComponentInstanceVector` | stand-in for the vector of the component pairs, now under one name |
| 0x00B25D00 | `CDeviceResetNotify`, `CEngineBase0C` | the two bases that give the 12-byte step; no shared header has them |

**Not in this kit.** Other landed units still name 0x0129AAF4, 0x006E7AB0, 0x00432EE9 and 0x0075C040 in ways of their own, as at HEAD.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: 54 rows take the PDB and STLport names of their functions (C_R3PLAIN_4)`
- Body: `Sort helpers, list and vector members, particle, engine and script functions had stand-in names, and callers used other names than the homes. They take the names of Ego_r.pdb and FableWin.pdb, or the STLport 4.6 name where the PDBs have no instance. One function is LACING_ADJUST of libvorbis. No shared header changes.`
