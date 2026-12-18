# CXD_D12_InputAndMeshRecords_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

There are 28 accepted names in DECISIONS.tsv and eight holds in LEFT.tsv. The pending check covered these names together with a separate correction to 00a47ef0 in CXD_C10_ListAndTreeOperations_1. This is a decisions-only kit with no staged source changes or landing-gate results.

## Superseded LEFT entries in CXD_D12_RenderAndWorldRecords_1

- **00a0d260.** Ego_r places CGameEvent::Valid at offset 38, the only field cleared by this body. FableWin 0318f5b0 supplies Uninitialise in the input-processing unit. The adjacent linked-list constructor and CAInputProcess methods are in the same unit in both the retail code and the debug reference.
- **00a2b200.** FableWin 0315d7a0 and 0315d860 identify separate GFSizeof instantiations for the mesh LOD and physics mesh record. The two retail copies at 00a2b1c0 and 00a2b200 have their respective mesh-size callees. Keep the member definitions at 00a244e0 and 00a25000. The forwarding template in GFSizeof.h accounts for the identical optimized bodies and register argument.

## Integration

- Keep CASoundBank.h slots 2 and 3 synchronized with CSoundBankLH. Their names are descriptive shared declarations. The bank passes the wide path through 0099af10.
- The jump at 00a47f50 identifies 00a47ef0 as base destruction for the steering list. The separate replacement in CXD_C10_ListAndTreeOperations_1 accompanies the constructors here. The two navigation-region lists are held because both use pointer-sized elements.
- The sample data size at 00a43960 makes 00a42af0 a lip-sync method. Review its local C3DMeshLODInfo model against CLipSyncDataBankEntry.h. Keep the placement copy at 00a49b70 from CXD_C10_GameAndEngineHelpers_1 and the ordinary destructor 00a489c0 in CXD_D12_GameAndEngineTypes_1 separate from scalar deletion.
- 00a5fb70 has only a relocation witness. Its owner is the constructor row 00a5fc30. No additional body is proposed. STLport names below were independently instantiated with VC7.1.

### Sound and lip sync

- **00a0b6c0**  `public: virtual void __thiscall CSoundBankLH::UnloadCompiledBank(void)`  
  Retail RTTI at 0129c9dc establishes CSoundBankLH. Its slot 2 deletes BackendBank at +10h and clears the pointer, following Load at 00a0b630. Use the descriptive name of slot 2 from CASoundBank.h.
- **00a0b6e0**  `public: virtual void __thiscall CSoundBankLH::SetSourceLugPath(class CWideString const &)`  
  00a0b6e0 to 0099af10. Retail slot 3 at 0129c9e8 forwards the source path through BackendBank slot 5. The callee 0099af10 is CWideString::GetAsCharArray. The shared CASoundBank.h declaration identifies the .lug path argument.
- **00a3fb60**  `void __fastcall std::_Construct<struct std::pair<struct std::pair<class CCharString, class CCharString>, class CSoundAtmosChannelLH *>, struct std::pair<struct std::pair<class CCharString, class CCharString>, class CSoundAtmosChannelLH *>>(struct std::pair<struct std::pair<class CCharString, class CCharString>, class CSoundAtmosChannelLH *> *, struct std::pair<struct std::pair<class CCharString, class CCharString>, class CSoundAtmosChannelLH *> const &)`  
  Placement copies two strings followed by the channel pointer. The adjacent typed uninitialized copy at 00a3fbc0, fill at 00a3fc00 and swap at 00a3fdc0 identify the nested pair. The separate 00a3fc40 entry has only one string.
- **00a40150**  `public: __thiscall std::list<class CSoundObjectLH *, class std::allocator<class CSoundObjectLH *>>::list<class CSoundObjectLH *, class std::allocator<class CSoundObjectLH *>>(class std::allocator<class CSoundObjectLH *> const &)`  
  One allocator argument and a 12-byte sentinel. The base constructor at 00a3ff40 precedes typed CSoundObjectLH pointer list teardown at 00a3ff60. The outer destructor at 00a40190 jumps there. The adjacent 00a401a0 allocates a 12-byte node.
- **00a42af0**  `public: unsigned long __thiscall CLipSyncDataBankEntry::CData::Sizeof(void) const`  
  00a42af0 to 00a43960. The first call is the lip-sync sample size at 00a43960, also bound by 00a42ea0. The second is async data at 009d5620. CLipSyncDataBankEntry.h places these pointers at +1ch and +24h in CData. The mesh LOD at 00a244e0 calls 00a893c0 instead. Spelling confirmed by Ego_r 00b54660 and FableWin 03110460.
- **00a47f90**  `public: __thiscall CLipSyncPhoneme::CLipSyncPhoneme(void)`  
  Default constructs Symbol and clears ID and Weight at +4 and +8, as defined in CLipSyncPhoneme.h. The subsequent CLipSyncPhoneme range copies at 00a484b0 and 00a48870 have the same 12-byte element. One-PDB spelling at FableWin 033e5230.
- **00a49d40**  `public: void * __thiscall CLipSyncPhonemeSample::'scalar deleting dtor'(unsigned int)`  
  Releases SampleFrame at +8 before Symbol at +0, then optionally deletes this. Ego_r places ID between them. Typed assignment at 00a49ce0 and the neighboring range copy at 00a49e00 establish the element. One-PDB spelling at FableWin 033fd610.
- **00a4ab60**  `public: void __thiscall CCountedPointer<class CSpeechFrame>::Reset(class CSpeechFrame *)`  
  00a4ab60 to 00a4a910. The call at 00a4958b supplies a new 1ch-byte speech frame before ReadFromFile at 00a49240. Reset stores the exact CSpeechFrame deletion callback in the count block. Spelling confirmed by Ego_r 006a67c0 and FableWin 033eafb0.

### Input and navigation

- **00a0d260**  `public: void __thiscall CGameEvent::Uninitialise(void)`  
  Clears just the Valid byte at +26h in the 40-byte Ego_r CGameEvent. The nearby processed-input methods from 00a0d300 manage four such events starting at +8. FableWin places Uninitialise in the input-process unit near CLinkedListPosition at 0318f1e0. One-PDB spelling at FableWin 0318f5b0.
- **00a0d280**  `public: __thiscall CLinkedListPosition::CLinkedListPosition(void)`  
  Zeros Data, Next and Previous in the 12-byte Ego_r CLinkedListPosition. The following CAInputProcess constructor and interface methods use the input process linked list. FableWin has CAInputProcess at 0318f160 and the position constructor at 0318f1e0. One-PDB spelling at FableWin 0318f1e0.
- **00a0e620**  `protected: void __thiscall std::deque<class C2DVector, class std::allocator<class C2DVector>>::_M_pop_back_aux(void)`  
  Frees the empty last buffer and backs up the deque finish cursor by one eight-byte element. The C2DVector map initializer at 00a0e310, iterator copy at 00a0e460 and fill at 00a0e700 identify this deque.
- **00a47ed0**  `public: __thiscall std::_List_base<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *, class std::allocator<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *>>::_List_base<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *, class std::allocator<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *>>(class std::allocator<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *> const &)`  
  The first allocator constructor creates a 12-byte sentinel. The corresponding destructor is 00a47ef0 reached by a jump at 00a47f50. CNavigatorExternalInterface::RemoveAgentListFromLists at 00a47d80 identifies pointers to vectors of const agent pointers.
- **00a47f30**  `public: __thiscall std::list<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *, class std::allocator<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *>>::list<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *, class std::allocator<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *>>(class std::allocator<class std::vector<class CSteeringAgent const *, class std::allocator<class CSteeringAgent const *>> *> const &)`  
  Same 12-byte node and allocator argument as 00a47ed0. This second constructor immediately precedes outer destructor 00a47f50, a jump back to base cleanup 00a47ef0. The vector pointer type is fixed by 00a47d80.
- **00a5fb70**  `public: static void __fastcall CCountedPointer<class CJoystick>::DeleteData(void *)`  
  00a60050 to 00a5fc30 to 00a5fb70. The typed joystick pointer constructor stores this delete callback at 00a5fc56. FableWin identifies the same constructor at 033a51b0. This is a relocation-only address with no independent source row. Spelling confirmed by Ego_r 00bffce0 and FableWin 033a5850.
- **00a7f0a0**  `public: void * __thiscall std::pair<long, class CCountedPointer<class CNavConnectorNode>>::'scalar deleting dtor'(unsigned int)`  
  Releases a counted value after a trivial four-byte key before checking deletion flags. The navigation unit uses mutable long keys and CNavConnectorNode values in the typed copy at 00a7f920 and assignment at 00a7faf0. The nearby 64-bit keys cannot place the pointer at +4. One-PDB spelling at FableWin 032c1cf0.

### Mesh records, animation and geometry

- **00a23fc0**  `public: virtual bool __thiscall C3DAnimationInfo::CAnimationData::IsResourceLoaded(void) const`  
  Slot 4 at 0129ce60 belongs to the CAnimationData table 0129ce50 by RTTI. It tests FileData at +30h through 009d54e0 or returns true if absent. The physics mesh sibling at 00a23ff0 uses a different table. Spelling confirmed by Ego_r 00b60210 and FableWin 03140470.
- **00a2ad10**  `unsigned long __fastcall GFPContainerSizeof<class CArray<class CMeshDataBankEntry *> const>(class CArray<class CMeshDataBankEntry *> const &)`  
  Counts the 12-byte array and four-byte entry pointers, adding each pointed object through Sizeof slot 2 if present. The adjacent counted entry fill at 00a2b120 and the mesh bank at 00a25420 identify the entry class. The debug helper takes the array by const reference. One-PDB spelling at FableWin 03156130.
- **00a2b1c0**  `unsigned long __fastcall GFSizeof<class C3DMeshLODInfo>(class C3DMeshLODInfo &)`  
  The template in GFSizeof.h forwards a T reference to T::Sizeof. This copy immediately before the physics specialization duplicates 00a244e0, calling C3DMesh2::Sizeof at 00a893c0 and async data at 009d5620. The debug file names both helper specializations in this order. One-PDB spelling at FableWin 0315d7a0.
- **00a2b200**  `unsigned long __fastcall GFSizeof<class CPhysicsMeshInfo::CMeshData>(class CPhysicsMeshInfo::CMeshData &)`  
  The second of two adjacent fastcall helper copies duplicates the member at 00a25000, calling CPhysicsMesh::Sizeof at 00a6c900 and async data at 009d5620. FableWin identifies GFSizeof for this nested type just after the LOD helper at 0315d7a0. GFSizeof.h confirms the reference argument and forwarding body. One-PDB spelling at FableWin 0315d860.
- **00a46460**  `class CCountedPointer<class C3DSkeletalMorphParameter> * __fastcall std::__copy<class CCountedPointer<class C3DSkeletalMorphParameter> *, class CCountedPointer<class C3DSkeletalMorphParameter> *, int>(class CCountedPointer<class C3DSkeletalMorphParameter> *, class CCountedPointer<class C3DSkeletalMorphParameter> *, class CCountedPointer<class C3DSkeletalMorphParameter> *, struct std::random_access_iterator_tag const &, int *)`  
  00a45410 to 00a46460. The typed Reset caller copies a range of eight-byte counted morph parameters. The return drops the destination, category and distance pointer. The following 00a464e0 destroys ranges of the same elements.
- **00a5e7b0**  `public: void * __thiscall CVertexShaderInput::CStreamInfo::'scalar deleting dtor'(unsigned int)`  
  StreamIndex precedes StreamFormat at +4. The embedded format frees DataElements at +8 before CBaseClass teardown. These Ego_r offsets and the adjacent typed stream copy 00a5e830 and vector assignment 00a5e9c0 establish the deletion record. One-PDB spelling at FableWin 02ddb930.
- **00a6fdc0**  `void __fastcall std::_Construct<struct std::pair<class CCharString, class C3DMeshVolume>, struct std::pair<class CCharString, class C3DMeshVolume>>(struct std::pair<class CCharString, class C3DMeshVolume> *, struct std::pair<class CCharString, class C3DMeshVolume> const &)`  
  Placement copies the string key, C3DMeshVolume::Name and the counted ConvexVolume from the Ego_r layout. The nearby median at 00a70020 and destructor at 00a70130 identify the exact pair.
- **00a72690**  `public: void __thiscall std::vector<struct std::pair<class CCharString, class C3DHelperPoint>, class std::allocator<struct std::pair<class CCharString, class C3DHelperPoint>>>::push_back(struct std::pair<class CCharString, class C3DHelperPoint> const &)`  
  00a72b90 to 00a72690 to 00a71fc0. Called by the named-entry insertion at 00a72b90. The typed overflow helper fixes the 20-byte record as a key and helper point. The dummy object overflow at 00a720e0 is separate.
- **00a72f40**  `class CPairToSingleFirst<class std::vector<class CCharString, class std::allocator<class CCharString>>> __fastcall std::for_each<struct std::pair<class CCharString, class C3DDummyObject> const *, class CPairToSingleFirst<class std::vector<class CCharString, class std::allocator<class CCharString>>>>(struct std::pair<class CCharString, class C3DDummyObject> const *, struct std::pair<class CCharString, class C3DDummyObject> const *, class CPairToSingleFirst<class std::vector<class CCharString, class std::allocator<class CCharString>>>)`  
  00a6d090 to 00a72f40. The physics mesh names method copies keys from 38h-byte dummy pairs. It returns the same CPairToSingleFirst functor as helper-point sibling 00a72ee0. The const input comes from GetAllDummyObjectNames.
- **00a73770**  `public: void __thiscall CVectorMap<class CCharString, class C3DHelperPoint, class CCompareString<class C3DHelperPoint>>::Sort(void)`  
  00a73770 to 00a735a0 to 00a72fa0. Clears Dirty after sorting 20-byte records. The typed introsort identifies the string key, helper point and CCompareString. The adjacent 00a73600 handles dummy objects. One-PDB spelling at FableWin 030f9560.
- **00a759e0**  `class CPlane * __fastcall std::copy<class CPlane const *, class CPlane *>(class CPlane const *, class CPlane const *, class CPlane *)`  
  00a755c0 to 00a759e0. CContainmentVolume::Initialise copies its const plane range into ContainmentPlanes. The 16-byte stride and returned destination end match the typed source and the existing copy definition. One-PDB spelling at FableWin 033d25d0.

### Files and memory

- **00a60950**  `void __fastcall std::_Construct<struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>, struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry>>(struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry> *, struct std::pair<class CWideString const, struct CChecksumCacheFile::CEntry> const &)`  
  Placement copy of the const wide string key and cache entry. The 34h-byte header at 00a60990 and typed lower bound at 00a609c0 establish the pair and the struct class key for CEntry.
- **00a643b0**  `public: void __thiscall CMemoryAllocatorBase::SetCurrentAlignment(void)`  
  Copies AlignmentShift and Alignment into the allocator globals. This matches the two corresponding CMemoryAllocatorBase fields and FableWin distinguishes setting current alignment from Align and StaticAlign. One-PDB spelling at FableWin 033bf260.

