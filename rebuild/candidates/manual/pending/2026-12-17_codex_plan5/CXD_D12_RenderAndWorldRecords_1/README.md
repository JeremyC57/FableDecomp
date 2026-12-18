# CXD_D12_RenderAndWorldRecords_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

The pending checker accepted 31 names among the 47 retail addresses reviewed. LEFT.tsv records 16 holds. This kit contains decisions only. It includes no staged files or landing-gate results.

## Integration and uncertainties

The reviewed bodies are out-of-line copies without direct callers in the binding ledger. The evidence below ties them to typed retail operations, object layouts and debug symbols. PDB addresses identify functions in those builds. The STLport placement helpers were independently spelled with VC7.1.

- **Landscape normals.** The two 106-byte functions round three scaled floats and return the packed word. Both match the return convention, exact length and owning module neighborhood in Ego_r. Keep them separate from 00be8b50, which writes the result through its object, and 00be8df0, which returns a reference.
- **Shader constants.** The call through slot 94 on the device at +1d4h uploads one vertex constant. Preserve the existing public method at 00989b00. The raw register version at 0098c560 has the private signature already declared in CShaderRenderManager.h.
- **Screen filters.** Reuse the nested state names from 00884490 and 00884a40. The first field of the state is a CThing intelligent pointer in Ego_r. Review the const qualifier in the older local model before landing.
- **Container helpers.** Coordinate with CXD_C10_HitLocationsAndMorphs_1 for 0081e030, CXD_C10_InsertionAndHeapSort_1 for 009b6830, CXD_C10_CountedPointerOperations_1 for 009d6a60 and CXD_C10_GameAndEngineMethods_1 for 00bddb90. The two ordinary navigation cleanup copies remain unresolved despite the identified deleting destructor. Keep the 00a16d70 hold.
- **Animation and mesh data.** The object and timing-event destructors use different bases. The constructors at 00ab0020 and 00aae170 give their retail string offsets. For the mesh-bank entry deletion, use the ordinary destructor spelling recorded at 00a0a3f0 in CXD_C10_GameAndEngineHelpers_1.

### Landscape, rendering and drawing

- **00883180**  `public: __thiscall NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState::CThingGraphicByPassFlagState(void)`  
  Ego_r gives thing at +0 and bypassReset at +8. Both are initialized to zero. The adjacent screen-filter reset map uses this nested state as its mapped type in erase 008834f0, create-node 008840d0 and clone 00884120. One-PDB spelling at FableWin 02a59050.
- **00884620**  `public: __thiscall std::map<class CThing *, class NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState, struct std::less<class CThing *>, class std::allocator<struct std::pair<class CThing *const, class NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState>>>::map<class CThing *, class NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState, struct std::less<class CThing *>, class std::allocator<struct std::pair<class CThing *const, class NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState>>>(void)`  
  Default constructor of the screen-filter reset map. The 20h-byte header fits a CThing pointer and the nine-byte bypass state with padding. Tree copy 00884490 and assignment 00884770 flank it. The typed map copy is at 00884a40. One-PDB spelling at FableWin 02a5ab30.
- **0098c560**  `private: void __thiscall CShaderRenderManager::SetVSConstant(long, float, float, float, float)`  
  The device is at +1d4h as at 0098c470. Slot 94 is IDirect3DDevice9::SetVertexShaderConstantF. This uploads one four-float vector to the raw register index. The public wrapper 00989b00 applies the layout offset and inlines this private helper, also declared in CShaderRenderManager.h. One-PDB spelling at FableWin 03035610.
- **009e1870**  `public: void __thiscall std::vector<class CQuickDrawTriInfo, class std::allocator<class CQuickDrawTriInfo>>::push_back(class CQuickDrawTriInfo const &)`  
  009e1870 to 009de890. The 60-byte triangle record is copied at 009de890. On overflow 009e1750 grows the same array. Use the global class spelling in both PDBs in place of the local QuickDraw struct. Spelling confirmed by Ego_r 00b34500 and FableWin 030e64d0.
- **00b96860**  `public: void * __thiscall std::pair<long const, class CCountedPointer<class CEngineSceneMap>>::'scalar deleting dtor'(unsigned int)`  
  The typed tree insertion 00b975e0 and structural copy 00b97980 establish a const long key and the counted scene map value. The pointer starts at +4. Its ordinary counted destructor is 00b95c40. This is the inner map entry, distinct from the outer map-of-maps value. One-PDB spelling at FableWin 02e33890.
- **00bdf0d0**  `public: void __thiscall CLocalDetailCacheMap::ClearCache(void)`  
  00bdf0d0 to 00bddb90. Passes FileBlockManager at +4 to QuadTree at +ch, then clears AreaUpdateList at +58h with the 16-byte range erase 00515bc0. Ego_r gives all three offsets and the C2DBoxI element. Spelling confirmed by Ego_r 00a921e0 and FableWin 02e3b460.
- **00be6790**  `private: unsigned long __thiscall CLandscapeBackgroundPatch::PackVertexNormal(class C3DVector const &)`  
  This 106-byte return-by-value copy lies between RelocateData 00be65a0 and Render 00be6f70 in the background patch unit. Ego_r places the same 106-byte function in Engine_Landscape_Background_Patch.obj after RelocateData 009c66a0. Rounds and packs the components as 11, 11 and 10 bits. Spelling confirmed by Ego_r 009c6980 and FableWin 02ce09b0.
- **00befc80**  `public: void __thiscall CVectorMap<struct std::pair<long, long>, class CEngineTextureDecal, class CKeyPairCompareLess<struct std::pair<long, long>, class CEngineTextureDecal>>::Sort(void)`  
  00befc80 to 00befc20. The typed sort at 00befc20 and its two inner sorts handle the decal pair keyed by pair<long,long>. This unconditionally applies Compare and clears Dirty. The conditional update wrapper follows at 00befca0. One-PDB spelling at FableWin 02ee5c70.
- **00bfdf60**  `private: unsigned long __thiscall CLandscapeLayerMesh::PackVertexNormal(class C3DVector const &)`  
  The 106-byte return-by-value copy lies between the layer mesh constructor 00bfddd0 and LoadForeground 00bfe050. The Ego_r constructor at 00a49460 and the 106-byte method in Engine_Landscape_Layer_Mesh.obj belong to the same class. The return is a packed unsigned long. Spelling confirmed by Ego_r 00a49a50 and FableWin 02dde0f0.

### World objects and actions

- **00806360**  `public: bool __thiscall NPlayerTargeting::CTargetPoint::operator==(class NPlayerTargeting::CTargetPoint const &)`  
  Compares the PThing values after GetPItem and then compares Index at +8. Ego_r places these fields first in CTargetPoint. The surrounding 008060c0 and 008065c0 iterate the same target-point type. Use the non-const bool member from FableWin. One-PDB spelling at FableWin 024dc2c0.
- **008249f0**  `public: void * __thiscall std::pair<long, class CCountedPointer<class CContainmentVolume>>::'scalar deleting dtor'(unsigned int)`  
  The typed pair assignment 00825090 and range destruction 00825ae0 use a long key and counted containment volume. Matching release and destructor bodies 00824390 and 00824480 precede this deletion. The pointer starts at +4. One-PDB spelling at FableWin 02252860.
- **0082cea0**  `public: void __thiscall std::vector<class CMinimapData, class std::allocator<class CMinimapData>>::push_back(class CMinimapData const &)`  
  0082cea0 to 0082cd80. Both the copy at 0082cac0 and overflow helper 0082cd80 agree on the 60-byte CMinimapData. This placement-copies one record or delegates to growth. Spelling confirmed by Ego_r 00734fb0 and FableWin 027d5c50.
- **0092c2e0**  `public: virtual __thiscall CCreatureAction_GetInBed::~CCreatureAction_GetInBed(void)`  
  The retail action base ends at +a8h. Ego_r GetInBed has PBed, AnimGroup and SleepAnimName at +b4h, +bch and +c0h. After the known 12-byte base shift this destroys both strings at +b4h and +b0h, then PBed at +a8h and the action base. The nearby sleep code starts at 0092c3b0. One-PDB spelling at FableWin 02b51520.
- **00a16e50**  `public: void * __thiscall CNavQuadTreeMap::'scalar deleting dtor'(unsigned int)`  
  The typed list at 00a17110 and 00a17390 stores CNavQuadTreeMap. This releases SectionName at +1ch and PQuadTree at +0, then conditionally deletes the record. Its layout and pointer type agree with Reset at 00a16640 and Ego_r.

### Appearance, geometry and animation

- **0081e150**  `public: void __thiscall CVectorMap<enum EHeroMorphType, class CTextureMorphEntry, class CKeyPairCompareLess<enum EHeroMorphType, class CTextureMorphEntry>>::Sort(void)`  
  0081e150 to 0081e030 to 0081db70. The typed introsort is for pairs of EHeroMorphType and CTextureMorphEntry. This unconditionally sorts the 24-byte range and clears Dirty. The following 40-byte particle and skeletal variants use different pairs. One-PDB spelling at FableWin 027bba10.
- **0086bde0**  `public: void __thiscall CRandomAppearanceMorph::AddBodyPart(enum EBodyPartType, unsigned long, unsigned long)`  
  0086bde0 to 0086e880. The layer index selects the body-part array. This appends a fresh BodyPartMesh with MeshIndex and Priority, an empty texture map and a cleared dirty flag. The typed vector push accepts this very record. Spelling confirmed by Ego_r 008575e0 and FableWin 0289a9b0.
- **00a0a4d0**  `public: void * __thiscall CMeshBankManager::CMeshDataBankInfo::'scalar deleting dtor'(unsigned int)`  
  The ordinary destructor 00a0a3f0 in CXD_C10_GameAndEngineHelpers_1 has the same cleanup. Ego_r CMeshDataBankInfo places BankHandle at +0 and MeshDataBank at +4. This releases the counted bank then the string, with bit-zero deletion and a this return.
- **00a30e20**  `public: void * __thiscall C3DGeneratorObject::'scalar deleting dtor'(unsigned int)`  
  The sole nontrivial field is ObjectName at +34h. C3DMeshStats stores these generators. Its nearby placement copy at 00a31e70 copies this string after a 52-byte block. This destroys the string and conditionally deletes the record. One-PDB spelling at FableWin 031f4d50.
- **00a31e70**  `void __fastcall std::_Construct<class C3DGeneratorObject, class C3DGeneratorObject>(class C3DGeneratorObject *, class C3DGeneratorObject const &)`  
  00a31e70 to 0099ec30. The two-register placement copy has no allocator argument. After the 52-byte prefix it copies ObjectName, BankIndex and UseLocalOrigin. The following 00a31ec0 names the element range.
- **00a46f30**  `public: __thiscall C3DSkeletalMorphParameter::CShared::CShared(void)`  
  Ego_r CShared holds PositiveTarget then NegativeTarget. Each C3DSkeletalMorphTarget contains Name and the bone morph array, 16 bytes in retail. This constructs two such records. Adjacent DeleteData 00a47040 and Reset 00a47060 name the nested class. One-PDB spelling at FableWin 0321d4a0.
- **00a989a0**  `public: virtual __thiscall C3DAnimFileObjectChunk::~C3DAnimFileObjectChunk(void)`  
  The 00ab0020 constructor and C3DAnimFileObjectChunk.h place Name immediately after CChunkedFileSuperChunk at retail +2ch. This destroys Name and tail-calls the superchunk destructor. The index members require no cleanup. One-PDB spelling at FableWin 03203e20.
- **00a989e0**  `public: virtual __thiscall C3DAnimFileTimingEventChunk::~C3DAnimFileTimingEventChunk(void)`  
  The timing-event constructor at 00aae170 puts Name at +10h. This releases that string then calls the plain chunk destructor at 00aa75c0. The trailing Time is scalar. Both chunk destructors occur in the FableWin animation-file unit. One-PDB spelling at FableWin 03203f90.
- **00ad1b60**  `public: void * __thiscall std::pair<struct std::pair<long, long> const, class CCountedPointer<class QuadricOptimiserInternals::CVertexPairContraction>>::'scalar deleting dtor'(unsigned int)`  
  The typed lower bound at 00ad24f0 and insert at 00ad4720 use the optimizer pair-of-long key. The counted contraction starts at +8. The separate float-key method in FableWin 034f0350 has the pointer at +4. One-PDB spelling at FableWin 034f0390.
- **00ad62b0**  `void __fastcall std::_Construct<class QuadricOptimiserInternals::CUniqueVertex, class QuadricOptimiserInternals::CUniqueVertex>(class QuadricOptimiserInternals::CUniqueVertex *, class QuadricOptimiserInternals::CUniqueVertex const &)`  
  00ad62b0 to 00ad3a10. Placement copy of a unique vertex. Its two unsigned-long index sets both use the same copy constructor. The typed copy-backward helper at 00ad6360 confirms the nested vertex type.
- **00ae47b0**  `public: __thiscall std::pair<class CCharString, unsigned long>::pair<class CCharString, unsigned long>(void)`  
  CParticleProgram construction 00ae3550 identifies ExportParticles at +88h as CVectorMap<CCharString,unsigned long>. This constructs the key at +0 then zeroes the value at +4. FableWin supplies the matching pair constructor. One-PDB spelling at FableWin 0335b2f0.

### Networking, definitions and files

- **0090ba50**  `public: void * __thiscall LHNetworkLib::DatagrammPacket::'scalar deleting dtor'(unsigned int)`  
  The socket server destructor 0090aa40 deletes these datagrams from ListOfUDPDatagramms. Source.ServerName at retail +ch is released before the char vector Data at +0. The adjacent ordinary destructor is 0090ba20. The flag controls the final delete. One-PDB spelling at FableWin 02c6fec0.
- **009b6c50**  `public: void * __thiscall std::pair<unsigned long, class CDefinitionManager::CDefClassInfo>::'scalar deleting dtor'(unsigned int)`  
  The vector element type is named by 009b7320 and 009b73e0. DefClassInfo follows the four-byte key and contains Name, AllocFunc and GlobalIndices. This frees the array at record +ch, destroys Name at +4 then conditionally deletes the pair. One-PDB spelling at FableWin 0307d2b0.
- **009b8970**  `public: void __thiscall CVectorMap<unsigned long, class CDefClassBase::CSubDefInfo, class CKeyPairCompareLess<unsigned long, class CDefClassBase::CSubDefInfo>>::Sort(void)`  
  009b8970 to 009b84c0 to 009b6830. The 12-byte range uses the same sort helper as 009b0200. The key is unsigned long and the value contains DefIndex and OriginalParentDefIndex. This sorts unconditionally and resets Dirty. One-PDB spelling at FableWin 03067d20.
- **009d7e10**  `public: __thiscall std::set<class CBankFileAsyncData *, struct std::less<class CBankFileAsyncData *>, class std::allocator<class CBankFileAsyncData *>>::set<class CBankFileAsyncData *, struct std::less<class CBankFileAsyncData *>, class std::allocator<class CBankFileAsyncData *>>(void)`  
  The adjacent tree erase 009d7760 and key erase 009d7f40 identify the CBankFileAsyncData pointer set. This 14h-byte sentinel fits its single pointer value. CBankFileAsync stores AsyncDataInstances and ReadsToRestart with that type. One-PDB spelling at FableWin 02ffb7a0.
- **009e5f60**  `void __fastcall std::_Construct<class CSymbolMap::CSymbolInfo, class CSymbolMap::CSymbolInfo>(class CSymbolMap::CSymbolInfo *, class CSymbolMap::CSymbolInfo const &)`  
  009e5f60 to 0099ec30. Placement copy of the 12-byte CSymbolMap entry. GroupName and EntryName are copied before Val. The neighboring LoadFromFile at 009e5c90 operates on this symbol map.
- **00b433c0**  `public: void __thiscall CCountedPointer<class CBankFileAsyncEntry>::Reset(class CBankFileAsyncEntry *)`  
  00b433c0 to 009d6a60. Reset adopts its argument by installing 009d6a60 as DeleteData, the callback also used when 009d58d0 creates a CBankFileAsyncEntry for 00b41e50. This direct callback identity distinguishes this row from neighboring static-map state block methods. One-PDB spelling at FableWin 02ccfa50.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 00a0d260, 00a2b200  CXD_D12_InputAndMeshRecords_1 (proposal only).
