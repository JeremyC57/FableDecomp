# CXD_C10_CountedPointerOperations_1

Base: 5dfdac7aea6805329a55c3f80b93facb8dc0dbfa

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 28 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 006e4bd0 (g08). The prior proof gained 4 reachable pick-any copies that differed. Resolve the emitting owners before a new port.
- 0082c5e0 (g08). The prior proof gained 10 reachable pick-any copies that differed. Resolve the emitting owners before a new port.

## Original review

All 30 proposed names passed the pending checker. The same-base tracker showed these rows open. These decisions need the shared engine pointer models and the corresponding caller declarations across lanes. This is a decisions-only handback with no source edits or landing gate claim.

## Integration

- Use engine/CCountedPointer.h. Its static DeleteData is fastcall and receives a void pointer. Many of the FreeSelf placeholders are this callback. The reset or adopting constructor records its address in CCPPointerInfo. The calling context distinguishes otherwise identical callback bodies.
- CUserProfileManager::Release at 00406df0 resets PClass, the same object that Get accesses at 0040d2a0. The FileInstaller spelling in 00401b80 is stale.
- At 00461b5c and 005c04eb replace the common CCPtr placeholder with two distinct specializations. The callers identify NHitLocations::CPhysicalPrimitiveBase and NInventory::CPerItemData. The CAction catalog label fits neither assignment.
- At 009a72d0 keep the registered CASoundManager Reset. Coordinate with the system-manager binder at 009a6610. At 009a42b0 and 009d6a60 distinguish a bank file read result from a bank file entry. The former has two callback stores in typed data-returning routines. Order 1104 moved here with its Reset.
- VC7.1 declaration probes corroborated the spelling of the pointer and STLport specializations. PDB addresses below are witnesses in their respective builds. For the uncalled placement copies and pair destructor, use the landed record layouts and corroborating application types. The pending checker and a direct retail reference scan leave ten unresolved cases listed in LEFT.tsv.

## Evidence

- **00406df0**  `public: static void __fastcall CUserProfileManager::Release(void)`  
  00401b80 to 00406df0 to 013b7d4c. Shutdown releases a static counted pointer. CUserProfileManager::Get at 0040d2a0 binds PClass at precisely 013b7d4c. The FileInstaller alias in GFUninitialise is incorrect. Ego_r 00405e00 and FableWin 0187a860 confirm the spelling.
- **00440d60**  `public: __thiscall std::vector<class C2DVector, class std::allocator<class C2DVector>>::~vector<class C2DVector, class std::allocator<class C2DVector>>(void)`  
  004ebe96 to 00440d60. CCardPositionsDef destroys Offset past the packed definition base at +3c. Ego_r identifies vector<C2DVector>. Only the allocation needs freeing. The corresponding typed copy constructor is 004ebe1a. One-PDB spelling at FableWin 01952658.
- **00461b5c**  `public: void __thiscall CCountedPointer<class NHitLocations::CPhysicalPrimitiveBase>::ShareData(class NHitLocations::CPhysicalPrimitiveBase *, class CCPPointerInfo *)`  
  00461acd to 00461b5c to 0044f3b2. CHitLocationDef assigns CPhysicalPrimitiveInit::PPrimitive. The Ego_r field uses NHitLocations::CPhysicalPrimitiveBase. The method releases the old pointer and shares the new block. One-PDB spelling at FableWin 0199b9f9.
- **004d76b8**  `public: __thiscall CCountedPointer<class NBBBMaths::CLinearSpline>::~CCountedPointer<class NBBBMaths::CLinearSpline>(void)`  
  004dcedd to 004d76b8. CTCLightningOrb destroys PSpline. The Ego_r member at +2c is a counted pointer to NBBBMaths::CLinearSpline. One-PDB spelling at FableWin 01bc6d01.
- **004d78ed**  `public: __thiscall CCountedPointer<class NEntityEvents::CEventBase>::~CCountedPointer<class NEntityEvents::CEventBase>(void)`  
  004e4913 to 004e1bbb to 004dfb5e to 004d78ed. CTCEntityEvents destroys Events at +0c. Ego_r gives a list of counted pointers to NEntityEvents::CEventBase. Clear destroys one pointer per node. The untyped call in 004dbe1d passes a pointer at offset zero. One-PDB spelling at FableWin 01c1d4af.
- **005c04eb**  `public: void __thiscall CCountedPointer<class NInventory::CPerItemData>::ShareData(class NInventory::CPerItemData *, class CCPPointerInfo *)`  
  005c0c24 to 005c077f to 005c04eb to 005c04bf. NInventory::CItem assigns PPerItemData via the typed assignment binder at 005c0c24. Its Ego_r type and the shared count-block operation agree. One-PDB spelling at FableWin 01f92160.
- **006400a0**  `public: static void __fastcall CCountedPointer<class NDisplayView::CViewBase>::DeleteData(void *)`  
  00640050 to 006400b0 to 006400a0. CDisplayViewManager::PCurrentView holds NDisplayView::CViewBase per Ego_r. The adoption code stores this fastcall DeleteData callback in the control block. One-PDB spelling at FableWin 0220f250.
- **006409a0**  `public: static void __fastcall CCountedPointer<class CTCLight::CLightInfo>::DeleteData(void *)`  
  00640df0 to 00641eb0 to 006409a0. CTCLight::PLightInfo uses the nested CLightInfo class per Ego_r. The adoption code stores this fastcall DeleteData callback in the control block. One-PDB spelling at FableWin 0222c7e0.
- **0067fc10**  `public: void __thiscall CCountedPointer<class NHitLocations::CPhysicalPrimitiveBase>::Reset(class NHitLocations::CPhysicalPrimitiveBase *)`  
  0067f810 to 0067fc10. CPhysicalPrimitiveInit::SetPPrimitiveFromType replaces PPrimitive. Ego_r nests CPhysicalPrimitiveBase in NHitLocations. One-PDB spelling at FableWin 01f996b0.
- **00695f80**  `public: __thiscall std::pair<class CCharString const, class CCountedPointer<class NCreatureAction::CActionEventBase>>::~pair<class CCharString const, class CCountedPointer<class NCreatureAction::CActionEventBase>>(void)`  
  The named pair layout releases its counted value at +4 and destroys the string key last through 0099eae0. CCreatureActionBase::RegisteredActionEvents at 013ba8bc is bound by 006932b0 with this exact value type. No direct relocation calls this destructor. One-PDB spelling at FableWin 01dc0bb0.
- **00696560**  `public: static void __fastcall CCountedPointer<class CAnimationEntry>::DeleteData(void *)`  
  00693030 to 00696830 to 00696560. CCreatureActionBase::SetAnimation resets a CAnimationEntry pointer. The value destructor releases its internal counted member. The adoption code stores this fastcall DeleteData callback in the control block. Ego_r 0051bdf0 and FableWin 01dbb5c0 confirm the spelling.
- **006e4bd0**  `void __fastcall std::_Construct<class NSpeechGainManager::CActiveDialogueInfo, class NSpeechGainManager::CActiveDialogueInfo>(class NSpeechGainManager::CActiveDialogueInfo *, class NSpeechGainManager::CActiveDialogueInfo const &)`  
  The landed placement copy models NSpeechGainManager::CActiveDialogueInfo and copies the intelligent pointer, dialogue fields and flags. Ego_r 0070d890 corroborates the nested name. No direct relocation caller.
- **0071ee70**  `public: __thiscall CCountedPointer<class CTCAppearanceMorphBase::CMeshMorphSet>::~CCountedPointer<class CTCAppearanceMorphBase::CMeshMorphSet>(void)`  
  007276d0 to 0071ee70. CTCSimpleAppearanceMorph destroys PMeshMorphSet at +0c. Its Ego_r type names CTCAppearanceMorphBase::CMeshMorphSet. One-PDB spelling at FableWin 01e4d360.
- **00732330**  `public: static void __fastcall CCountedPointer<class CTCSpotLight::CSpotLightInfo>::DeleteData(void *)`  
  00731e20 to 007323d0 to 00732330. CTCSpotLight resets its nested CSpotLightInfo pointer in OnCreate. The adoption code stores this fastcall DeleteData callback in the control block. One-PDB spelling at FableWin 02584ab0.
- **0073cc90**  `public: static void __fastcall CCountedPointer<class NAnimationEntryBodge::CAnimEntryLite>::DeleteData(void *)`  
  00861e60 to 0073d180 to 0073cc90. The typed adopting constructor in GetRandomAnimationFromCreature uses NAnimationEntryBodge::CAnimEntryLite. The adoption code stores this fastcall DeleteData callback in the control block. One-PDB spelling at FableWin 024c52f0.
- **0082c5e0**  `void __fastcall std::_Construct<class CMiniMapDisplay::CMarkerInfo, class CMiniMapDisplay::CMarkerInfo>(class CMiniMapDisplay::CMarkerInfo *, class CMiniMapDisplay::CMarkerInfo const &)`  
  The landed placement copy identifies CMiniMapDisplay::CMarkerInfo. The same marker element occurs in typed list clear at 00440730 called by 00442610. No direct relocation caller.
- **00834970**  `public: static void __fastcall CCountedPointer<class CThingAICreature::CRelationshipsInit>::DeleteData(void *)`  
  008315c0 to 00834d30 to 00834970. The typed Reset in ConstructFromLevelScript identifies CThingAICreature::CRelationshipsInit. The adoption code stores this fastcall DeleteData callback in the control block. One-PDB spelling at FableWin 01d79d80.
- **009a42b0**  `public: static void __fastcall CCountedPointer<class CBankFileAsyncData>::DeleteData(void *)`  
  009a4490 to 009a42b0. BeginReadData and BeginReadDataAutoAlloc return counted CBankFileAsyncData. The callback immediates at 009d60a6 and 009d618f both store 009a42b0. Their data and the entry at 009d6a60 are different objects. One-PDB spelling at FableWin 02ccffc0.
- **009a4490**  `public: void __thiscall CCountedPointer<class CBankFileAsyncData>::Reset(class CBankFileAsyncData *)`  
  009a4490 to 009a42b0. Reset stores the same typed CBankFileAsyncData deleter as BeginReadData at 009d60a6. One-PDB spelling at FableWin 02ccf5f0.
- **009a72d0**  `public: void __thiscall CCountedPointer<class CASoundManager>::Reset(class CASoundManager *)`  
  009a6610 to 009a72d0 to 009a6c00. Keep the existing header-based CASoundManager spelling for the sound manager Reset. The adopted instance is a derived CSoundManagerLH. The 009a6c00 DeleteData binder confirms the base type.
- **009d6a60**  `public: static void __fastcall CCountedPointer<class CBankFileAsyncEntry>::DeleteData(void *)`  
  00b41e50 to 009d58d0 to 009d6a60. CBankFileAsync::GetAsyncEntry creates CBankFileAsyncEntry. The deleter dispatches its virtual destructor. Reset at 00b433c0 stores the same callback. The adoption code stores this fastcall DeleteData callback in the control block. One-PDB spelling at FableWin 02cd0010.
- **00a45d20**  `public: __thiscall CCountedPointer<class C3DSkeletalMorphParameter::CShared>::~CCountedPointer<class C3DSkeletalMorphParameter::CShared>(void)`  
  00a46420 to 00a45d20. C3DSkeletalMorphParameter destroys SharedData. The Ego_r member at +0c is a counted pointer to its nested CShared. One-PDB spelling at FableWin 0321e800.
- **00a51190**  `public: static void __fastcall CCountedPointer<class C3DAnimationSequence>::DeleteData(void *)`  
  00a4fe60 to 00a52ce0 to 00a51190. InitialiseSharedAnimation resets a C3DAnimationSequence pointer. The adoption code stores this fastcall DeleteData callback in the control block. One-PDB spelling at FableWin 032302b0.
- **00a511a0**  `public: static void __fastcall CCountedPointer<class C3DAnimationSequenceData>::DeleteData(void *)`  
  00a4fe60 to 00a52d90 to 00a511a0. InitialiseSharedAnimation separately resets a C3DAnimationSequenceData pointer. The adoption code stores this fastcall DeleteData callback in the control block. One-PDB spelling at FableWin 032302e0.
- **00a5fda0**  `class CCountedPointer<class CJoystick> * __fastcall std::__copy<class CCountedPointer<class CJoystick> *, class CCountedPointer<class CJoystick> *, int>(class CCountedPointer<class CJoystick> *, class CCountedPointer<class CJoystick> *, class CCountedPointer<class CJoystick> *, struct std::random_access_iterator_tag const &, int *)`  
  00a5ffd0 to 00a5fda0. CInputManagerDX clears the PJoysticks vector. The Ego_r element is a counted pointer to CJoystick. The signed eight-byte stride loop assigns a mutable range and returns the advanced destination. The two tag arguments follow STLport __copy.
- **00a8e000**  `public: __thiscall CCountedPointer<class CTriangleStripifierBase>::~CCountedPointer<class CTriangleStripifierBase>(void)`  
  00a8e040 to 00a8e000. C3DMeshStripifier destroys the fast and high quality stripifiers. Both are counted pointers to CTriangleStripifierBase in Ego_r. One-PDB spelling at FableWin 0340bb70.
- **00a94c70**  `public: __thiscall CCountedPointer<class C3DMeshPartitionElement>::~CCountedPointer<class C3DMeshPartitionElement>(void)`  
  00ac3960 to 00a94c70. C3DMeshFilePartitionChunk destroys PartitionTree. Its Ego_r member at +10h uses C3DMeshPartitionElement. One-PDB spelling at FableWin 033005d0.
- **00a9a350**  `public: __thiscall CCountedPointer<class CChunkedFileSuperChunk>::~CCountedPointer<class CChunkedFileSuperChunk>(void)`  
  00aa79c0 to 00a9a350. LoadChunkedFile releases the temporary root pointer after reading it. Ego_r CChunkedFile::RootChunk is a counted pointer to CChunkedFileSuperChunk. One-PDB spelling at FableWin 031474a0.
- **00ab36b0**  `public: void __thiscall CCountedPointer<class C3DAnimationBuilder::CBoneInfo>::Reset(class C3DAnimationBuilder::CBoneInfo *)`  
  The Reset code stores callback 00ab3640. The typed DeleteData binder at 00ab1f30 and the CBoneInfo destructor at 00ab34c0 identify C3DAnimationBuilder::CBoneInfo. One-PDB spelling at FableWin 03488ed0.
- **00ac3a40**  `public: void __thiscall CCountedPointer<class CArray<class C3DTriangle2>>::Reset(class CArray<class C3DTriangle2> *)`  
  00ac3a40 to 00ac3a10. Reset explicitly stores the typed DeleteData callback of the CArray<C3DTriangle2> specialization. One-PDB spelling at FableWin 0349a0d0.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 004ac700  CXD_D12_QuestData_1 (proposal only).
