# NE3_STL_1: STLport list, vector, tree, queue and stack instances take their real names, together with the callers that bind them

61 rows, 47 tracker moves: 31 split_unknown -> agree_std, 10 split_unknown -> agree_pdb, 3 split_fixable -> agree_pdb, 2 agree_unverified -> agree_pdb, 1 split_unknown -> agree_descriptive (0 descriptive lines, 0 placement lines).

**Problem.** The rows were catalog guesses (`CActiveFile::OnReadFinished`, `CDisplayManager::CopyBackBufferToTexture`, `CGameEvent::AddUBYTE`) or a tree model of their own, and each caller bound
one more made-up class for the same address.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3).
- Each instance is an explicit instantiation of stlport/fable_containers.h, fable_map.h or fable_deque.h, in the form of a landed row named in its comment.
- Callers declare the called member with `template <>` (declaration only) or use the header's out-of-line opt-in, so the call binds the row's own name.
- Pairs: 0x0052E050 is ~_Rb_tree (lower body), 0x0052E1E0 is ~set (higher body). 0x0046EE0A / 0x0046F191 are the protected _M_clear of the two vectors.
- 0x0046ED15 and 0x0046F06A (vector::operator=) take the names their caller 0x0046CE2D binds. Both use the `_vector.c` operator= of the shared stlport/fable_containers.h (recipe of the landed 0x005C1F42); no local STL model.
- 0x00A25A70 CanUnload and 0x00A25AE0 UnloadResource belong to the nested class C3DAnimationInfo::CAnimationData (both PDBs); CanUnload is const.
- 0x0046EFB8 is __copy_ptrs with a const source: its only callers, both in operator= 0x0046ED15, pass the iterators of the const argument (form of the landed 0x0046F565).
  It shared one spelling with 0x004761AA, the copy with a mutable source; now each address has its own.
- 0x007555F0 (CTCHeroRememberCrimes constructor) used a local `CCrimeMap` whose constructor carried the made-up name that 0x0057CDB5 bound to 0x00581114. It takes the shared
  std::map<CCharString, std::pair<long, long> >, so that spelling is gone everywhere. Its own name and bytes do not change.
- 0x004DB748 (clear of the EQuestCardPrerequisite tree) moves too: 0x004DD118 was its last wrong caller. The tracker counts it as descriptive, because the landed name is on that list.
- Seven callees outside the kit move, because the kit respells their last wrong callers. Their own names were right already. Callee and those callers:
  0x00450A58: 0x004532E6, 0x0046F06A, 0x0046F191; 0x0046F4A4: 0x0046F06A; 0x00493BF4: 0x00494168; 0x0059AEF9: 0x0059B310; 0x005F861E: 0x005F939F;
  0x006553D0: 0x00655A86; 0x006553FD: 0x00655AA4.
- Two landed units outside the list held copies of new selves that differ from retail (gate step 6b); both are edited here. Their own functions are unchanged.
  0x00443E20 (~CSubtitleRenderer) let its local queue model build `queue()` implicitly; it now declares the constructor 0x00494168. 0x005954AD (~CFrontEndManager, a size unit) emitted its
  own size-form ~_Rb_tree<EEvent>; it now takes the existing opt-in FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (26 copies gone, the 77 left identical to HEAD).
- Copies that equal their home now: 0x0052D6B0, the const find in a speed-optimised unit, expands `_M_find` and still emits an unreferenced copy of it. An explicit specialization, written under the size
  setting (the form stlport/fable_map.h uses for the lookup 0x005D83B3), makes that copy identical to the home 0x0042A82B; find itself stays 71 bytes, EQ. 0x0046F06A does the same with `size()`, at speed (home 0x0043CAC0, 29 bytes).
- 0x0052E2F0 (deleting destructor of NUISystem::CObserver) had a made-up base class, and its class table was wrong at HEAD. The class now has the eight slots of 0x01246020 under their Ego_r.pdb names, no base (as
  the RTTI says) and its member PreventObservation, so the table is proven and the constructor copy equals the landed 0x0052D9E0 (59 bytes).
- 0x0057CDB5 and 0x0065B400 (constructors of CTCHeroStats and CTCVillage) declare their class's destructor only (0x005814E5, 0x0065B598: functions of their own in retail), so their objects no longer hold a differing copy of it.
- Pick-any debt, one line (T3_ADD.tsv): 0x005954AD still emits a 5-byte ~set<EEvent>, `jmp ~_Rb_tree`, where the home 0x0052E1E0 has 66 bytes. Nothing in the object refers to it, HEAD has it already, and
  the home links first. Tried without success: the size pragma after fable_map.h (copies unchanged), the size pragma after all headers (the row's own function becomes 206 bytes instead of 213),
  a forced-inline destructor (VC7.1 still emits the copy, measured on a reduced model).
- 0x005953E2 starts from the version kit B_SH_LISTCLEAR_1 landed (its `_List_base` model is kept); only the binding of 0x0059B310 changes.
- 0x005954AD renames nothing, so it goes through the unchanged-function proof (leafeq of its own function and pk_all) of $S/gen4/tools/rb_ne2.py, VIRT.tsv.
- Residual text hit, one hand line in RESIDUAL_OK.tsv: `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` at 0x00A21250. The row 0x0048CA00 landed after the census cache was made; it holds the old spelling only in a comment, and its object refers to nothing but _free (logs/residual_00a21250.txt).
- 0x005F9F14, 0x005F9F37 (list NR4), 0x0057FDBD and 0x00A22330 only change what they call; their own names are not touched here.

**Edit.** One shared header: stlport/fable_deque.h gets four guarded opt-ins (STLport 4.6 `explicit deque(const allocator_type&)`, `queue()` with its body, `queue()` declared only, `~deque()` and `~_Deque_base()` declared only).
The held pair 0x00512890 / 0x005142E0 (list of CThingAICreature pointers) is not here: two of its callers are also edited by account B's kit for 0x004B8940 / 0x004B96F0.

**0x0042A82B.** The landed `_M_find` of the CUIState tree was written as a plain member; STLport 4.6 declares it as a member template (`template <class _KT> .. _M_find(const _KT&) const`), the form of the landed
instances 0x0042B467, 0x006BCF50, 0x00756350 and 0x009D2DD0 and of the copy that NUISystem::CManager::Action 0x0041E6D3 emits and calls through `map::find`. The row takes the template spelling, and its callers
0x0042B402 and 0x0042B6DC call it so (before: a made-up helper); the address moves to agree_std. All copies in 0x0041E6D3, 0x0042B402 and 0x0042B6DC are identical, so 0x0041E6D3 stays as it is.

**Tests.** Three replaced, because they linked the row under its old stand-in name; the others are unchanged.

| row | old checks | new checks |
|---|---|---|
| 0x0046EE0A | the first call runs for a block and for none; its second argument in the empty case; free runs once, only for a block | the same, plus the exact range and the freed pointer |
| 0x0046F191 | the block is freed when there is one (a mark written into it); the empty case runs through | the block is freed exactly once by pointer, the destroy range, and the counts in the empty case |
| 0x00581114 | the constructor returns its object (the callee was a stub) | the same, plus the built empty tree: header linked to itself, no root, size 0, nothing written past the object |

| address | verdict | name | evidence |
|---|---|---|---|
| 0x0042A82B | proven | `??$_M_find@K@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@1@ABK@Z` | STLport 4.6 _tree.h; bytes unchanged; callers map / _Rb_tree find of the same tree |
| 0x0042B402 | proven | `?find@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@ABK@Z` | callee 0x0042a82b is landed _M_find of _Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>>; callers are the landed non-const CChangingStateComponent::GetState / GetCurrentState |
| 0x0042B6DC | proven | `?find@?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@ABK@Z` | the landed caller 0x0041E6D3 binds this address with it; its callee 0x0042A82B is the landed _M_find of the same tree |
| 0x00443E20 | caller | `??1CSubtitleRenderer@@UAE@XZ` | caller, see Names |
| 0x004532C3 | proven | `??1?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@QAE@XZ` | called twice by ~CPlayerGuiDef 0x00459e46 for the vector members QuickAccessItemButtons and ContextSensitiveItemButtons |
| 0x004532E6 | proven | `??1?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QAE@XZ` | called twice by ~CPlayerGuiDef 0x00459e46 for the vector members AbilityButtons and SpecialAbilityButtons |
| 0x00459E46 | caller | `??1CPlayerGuiDef@@UAE@XZ` | caller, see Names |
| 0x0046ED15 | proven | `??4?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@QAEAAV01@ABV01@@Z` | caller, see Names |
| 0x0046EE0A | proven | `?_M_clear@?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@IAEXXZ` | STLport 4.6 _vector.h _M_clear (destroy, then free): called from landed vector<CQuickAccessItemButtonGuiDef>::_M_insert_overflow and operator=; the destructor of the same vector is another body |
| 0x0046EFB8 | proven | `??$__copy_ptrs@PBVCQuickAccessItemButtonGuiDef@@PAV1@@std@@YIPAVCQuickAccessItemButtonGuiDef@@PBV1@0PAV1@ABU__false_type@0@@Z` | caller, see Names |
| 0x0046F06A | proven | `??4?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QAEAAV01@ABV01@@Z` | caller, see Names |
| 0x0046F191 | proven | `?_M_clear@?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@IAEXXZ` | STLport 4.6 _vector.h _M_clear (destroy, then free): called from landed vector<CAbilityButtonGuiDef>::_M_insert_overflow and operator=; the destructor of the same vector is another body |
| 0x00476816 | caller | `?_M_insert_overflow@?$vector@VCAbilityButtonGuiDef@@` | caller, see Names |
| 0x0049166E | caller | `??0CSubtitleRenderer@@QAE@ABVCGraphicDataBank@@@Z` | caller, see Names |
| 0x00494168 | proven | `??0?$queue@VCSetTextInfo@CSubtitleRenderer@@V?$deque@VCSetTextInfo@CSubtitleRenderer@@V?$allocator@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@@std@@QAE@XZ` | no-argument constructor of member CSubtitleRenderer::TextInfoQueue; the STLport deque constructor takes an allocator, so this is the adaptor |
| 0x004DD118 | proven | `??1?$_Rb_tree@W4EQuestCardPrerequisite@@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@U?$_Select1st@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@3@U?$less@W4EQuestCardPrerequisite@@@3@V?$allocator@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@3@@std@@QAE@XZ` | ~CQuestCardDef 0x004e2365 calls it for member Prerequisites, map<EQuestCardPrerequisite,long> in Ego_r.pdb |
| 0x004DF8CB | proven | `??0?$map@W4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@4@@std@@QAE@XZ` | the constructor of the owning class calls it for member CWeaponDef::WeaponTrails |
| 0x004E2365 | caller | `??1CQuestCardDef@@UAE@XZ` | caller, see Names |
| 0x004E2612 | caller | `??0CWeaponDef@@QAE@XZ` | caller, see Names |
| 0x004E76DF | proven | `??0?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@3@@std@@QAE@XZ` | the constructor of the owning class calls it for member CTCInventoryClothing::MorphPrimitiveHandles |
| 0x004E7CC3 | caller | `??0CTCInventoryClothing@@QAE@AAVCThing@@@Z` | caller, see Names |
| 0x0052CEB0 | caller | `?GetState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@K@Z` | caller, see Names |
| 0x0052CEE0 | caller | `?GetState@CChangingStateComponent@NUISystem@@UBEPBVCUIState@2@K@Z` | caller, see Names |
| 0x0052CF10 | caller | `?GetCurrentState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@XZ` | caller, see Names |
| 0x0052D6B0 | proven | `?find@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Const_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@ABK@Z` | caller is the landed const method CChangingStateComponent::GetState 0x0052cee0 (?GetState@CChangingStateComponent@NUISystem@@UBEPBVCUIState@2@K@Z) on its CUIState map |
| 0x0052E050 | proven | `??1?$_Rb_tree@W4EEvent@NUISystem@@W412@U?$_Identity@W4EEvent@NUISystem@@@std@@U?$less@W4EEvent@NUISystem@@@4@V?$allocator@W4EEvent@NUISystem@@@4@@std@@QAE@XZ` | lower body of the pair over _M_erase 0x0052dca0; reached by a jmp in 0x005954ad; the higher body 0x0052e1e0 is ~set |
| 0x0052E1E0 | proven | `??1?$set@W4EEvent@NUISystem@@U?$less@W4EEvent@NUISystem@@@std@@V?$allocator@W4EEvent@NUISystem@@@4@@std@@QAE@XZ` | callee 0x0052dca0 is landed _M_erase of _Rb_tree<NUISystem::EEvent,...,_Identity>; ??_GCObserver 0x0052e2f0 calls it for the set EventsToObserve |
| 0x0052E2F0 | caller | `??_GCObserver@NUISystem@@UAEPAXI@Z` | caller, see Names |
| 0x0057CDB5 | caller | `??0CTCHeroStats@@QAE@AAVCThing@@@Z` | caller, see Names |
| 0x0057F58E | proven | `?clear@?$_List_base@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXXZ` | landed CTCHeroStats::OnSerialise 0x0057e2f1 binds this spelling; member CTCHeroStats::Marriages is list<CHeroMarriageInfo> |
| 0x0057FDBD | caller | `??1list_T_0057fdbd@std@@` | caller, see Names |
| 0x00581114 | proven | `??0?$map@VCCharString@@UMirroredCriminalStatus@CTCHeroStats@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@5@@std@@QAE@XZ` | the constructor of the owning class calls it for member CTCHeroStats::OutstandingCrimes |
| 0x005953E2 | caller | `??0CFrontEndManager@NUISystem@@QAE@XZ` | caller, see Names |
| 0x005954AD | caller | `??1CFrontEndManager@NUISystem@@UAE@XZ` | caller, see Names |
| 0x0059B310 | proven | `??0?$stack@PAVCComponent@NUISystem@@V?$deque@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@std@@QAE@XZ` | no-argument constructor of member CFrontEndManager::m_stackScreens, a stack in Ego_r.pdb |
| 0x005F939F | proven | `??$__destroy_aux@PAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@0ABU__false_type@0@@Z` | a landed caller binds this spelling |
| 0x005F9F14 | caller | `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` | caller, see Names |
| 0x005F9F37 | caller | `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` | caller, see Names |
| 0x00646C44 | caller | `?DrawStatBarOnLeft@CMultiStatBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z` | caller, see Names |
| 0x00646DBD | caller | `?DrawStatBarOnLeft@CAutoPickupBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z` | caller, see Names |
| 0x00655A86 | proven | `?pop_front@?$list@VCStatUpdate@CMultiStatBar@NPlayerGui@@V?$allocator@VCStatUpdate@CMultiStatBar@NPlayerGui@@@std@@@std@@QAEXXZ` | the erase callee is landed for list<CStatUpdate> |
| 0x00655AA4 | proven | `?pop_front@?$list@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAEXXZ` | the erase callee is landed for list<CAutoPickup> |
| 0x0065B400 | caller | `??0CTCVillage@@QAE@AAVCThing@@@Z` | caller, see Names |
| 0x0065F1AD | proven | `??0?$_List_base@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x28; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F1DF | proven | `??0?$_List_base@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x3c; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F211 | proven | `??0?$_List_base@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x48; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F243 | proven | `??0?$_List_base@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x4c; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F25E | proven | `??0?$_List_base@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x50; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F279 | proven | `??0?$_List_base@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x54; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F294 | proven | `??0?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x58; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F2AF | proven | `??0?$_List_base@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x5c; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F2CA | proven | `??0?$_List_base@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x60; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0065F2E5 | proven | `??0?$_List_base@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@1@@Z` | CTCVillage ctor 0x0065b400 constructs the list member at +0x70; member order in Ego_r.pdb and engine/CTCVillage.h fixes T |
| 0x0074F4B0 | proven | `??0?$_STLP_alloc_proxy@PAU?$pair@JVCCharString@@@std@@U12@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@JVCCharString@@@std@@@1@PAU?$pair@JVCCharString@@@1@@Z` | caller CHeroBoastsScript::Main 0x00ce1af0 binds the _STLP_alloc_proxy constructor on pair<long,CCharString> |
| 0x007555F0 | caller | `??0CTCHeroRememberCrimes@@QAE@AAVCThing@@@Z` | caller, see Names |
| 0x00A21250 | proven | `??1?$_List_base@VCWall@@V?$allocator@VCWall@@@std@@@std@@QAE@XZ` | landed push_back<CWall> 0x00a88b10 and Ego_r.pdb CSBCCorridor::Walls list<CWall>; the CSBCCorridor deleting destructor 0x00a22330 (symbol map P1) calls it |
| 0x00A22330 | caller | `??_GCSB_Derived_00a22330@@UAEPAXI@Z` | caller, see Names |
| 0x00A25A70 | proven | `?CanUnload@CAnimationData@C3DAnimationInfo@@QBE_NXZ` | symbol map P1; the only CAnimationData::CanUnload in the PDB sets, and it is const and nested in C3DAnimationInfo |
| 0x00A25AE0 | proven | `?UnloadResource@CAnimationData@C3DAnimationInfo@@UAE_NXZ` | caller, see Names |
| 0x00A29E70 | proven | `??E?$_Rb_tree_iterator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Const_traits@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@@std@@QAEAAU01@XZ` | the _Nonconst_traits increment of the same map is landed at 0x00a29da0, so this second body is the _Const_traits one |
| 0x00CE1AF0 | caller | `?Main@CHeroBoastsScript@NScript@@UAEXXZ` | caller, see Names |

**Reached copies (gate step 5 beforehand).** One new: 0x007555F0 stores the class table 0x0126980C, whose deleting destructor destroys the map member. NOHOME_BOOK.tsv books `~map<CCharString, pair<long, long>>` at
retail's 0x00756AB0, which that deleting destructor (0x00756CC0) calls; it grades EQ there. The row 0x00756AB0 takes the name in kit NE3_TREE_1.

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 61 rows, none new.

**Definers.** The 38 new selves were compared with every landed object that defines one of them (gate step 3d's definer census over all landed objects, before the build): 12 landed copies in 10 units, 9 identical. The other three, in 0x005954AD and 0x00443E20, are fixed in this kit (see Names), but for the one unreferenced ~set copy that T3_ADD.tsv books.

**Move predictions corrected after the build.** Three, checked by hand; the build's own tracker records (base.json, after.json) then agree with the list.
- 0x0046ED15 -> agree_pdb (predicted agree_std): `??4?$vector@VCQuickAccessItemButtonGuiDef@@..` is listed in the PDB name sets (ghidra_out, two hits plus the release object list), so the tracker rates it as a PDB name.
- 0x0046F020 -> agree_std (not predicted): the row already has the STLport `_M_allocate_and_copy` name at HEAD; its only made-up binding, `AllocateCopy` in 0x0046ED15, goes with this kit.
- 0x004DB748 -> agree_descriptive (predicted agree_pdb): the row's own name has a line in descriptive_names.tsv, so the tracker rates it as descriptive once its callers agree.

**Class tables (gate step 6 beforehand).** vtgate2 on every object that defines a `??_7` symbol, against its HEAD object: 13 objects, 11 with HEAD's verdict, 2 changed and now
GATE2 OK. 0x0049166E (CSubtitleRenderer) declares its destructor 0x00443E20, so slot 0 keeps retail's deleting destructor (HEAD OK, stays OK). 0x007555F0
(CTCHeroRememberCrimes) declares the seven functions its class overrides (slots 1, 6, 8, 9, 21, 22, 23), so its table is right now (HEAD BAD).

**Names still open at the link.** 5 row(s): the callers in this kit take the right name, and the row's own source still defines a made-up one. The name did not resolve before the kit either.
| row | who changes it | callers in this kit |
|---|---|---|
| 0x00450A3C | account B | 0x004532C3, 0x0046ED15, 0x0046EE0A |
| 0x004DD170 | kit NE3_SELF_1 | 0x004E76DF |
| 0x004DD342 | kit NE3_SELF_1 | 0x004DF8CB |
| 0x0057FDA2 | kit NE3_SELF_1 | 0x0057CDB5 |
| 0x005805E3 | kit NE3_SELF_1 | 0x00581114 |

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: STLport list, vector, tree, queue and stack instances take their real names with their callers, 47 tracker moves (kit NE3_STL_1)`
- Body: `Thirty-two instances of STLport containers move from catalog guesses to explicit instantiations of the shared headers, two vector assignments and the nested C3DAnimationInfo::CAnimationData methods are renamed, and twenty-one callers bind the new names.`
