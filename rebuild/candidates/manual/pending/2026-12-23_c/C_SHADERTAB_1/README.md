# C_SHADERTAB_1: shader classes, vertex buffers, landscape patch and local detail primitives write whole class tables, 75 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

75 rows. 15 functions take another name; the others keep theirs and only call by better names. Shared headers: 11 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SHADERTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00987E20 | `CPixelShader::~CPixelShader(void)` | `CPixelShader::~CPixelShader(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0098DE90 | `void * CShaderRenderManager::ScalarDeletingDestructor(unsigned int)` | `void * CShaderRenderManager::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009BE1E0 | `CVertexShader::~CVertexShader(void)` | `CVertexShader::~CVertexShader(void)` | FableWin.pdb, Ego_d.pdb |
| 0x009E27E0 | `CVertexBufferBase::CVertexBufferBase(void)` | `CVertexBufferBase::CVertexBufferBase(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00A5ED00 | `void * CPixelShaderData::`scalar deleting dtor'(unsigned int)` | `void * CPixelShaderData::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A62FC0 | `CVertexShaderData::CVertexShaderData(void *, void *, long, long, long)` | `CVertexShaderData::CVertexShaderData(IDirect3DVertexDeclaration9 *, IDirect3DVertexShader9 *, _D3DVERTEXELEMENT9 const *, CCharString const &, CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A63020 | `CVertexShaderConstructorView::CVertexShaderConstructorView(CShaderBytecodeArray const *...` | `CVertexShader::CVertexShader(CArray<unsigned long> const &, _D3DVERTEXELEMENT9 const *, CCharString const &, CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A630D0 | `void * CVertexShaderData::`scalar deleting dtor'(unsigned int)` | `void * CVertexShaderData::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B6D6A0 | `bool CEngineWaterRenderer::SetEffectQuality(CEffectQualitySettings_00b6d6a0 const *)` | `bool CEngineWaterRenderer::SetEffectQuality(CEngineVideoOptionsDef const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B7EE60 | `void * CEngineWaterRenderer::ScalarDeletingDestructor(unsigned int)` | `void * CEngineWaterRenderer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDAEC0 | `[thunk]: void CMulti_00bdaf60::Override_00bdaf60`adjustor{4}'(void)` | `[thunk]: void * CEngineLandscapeMemoryManager::`vector deleting dtor'`adjustor{4}'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDAF60 | `void * CEngineLandscapeMemoryManager_scalar_deleting_destructor(CEngineLandscapeMemoryM...` | `void * CEngineLandscapeMemoryManager::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDF6D0 | `void CLocalDetailPrimitiveBase::RenderUpdate(int, int, int, int, int)` | `void CLocalDetailPrimitiveBase::RenderUpdate(CEngineCamera const &, bool, unsigned long, CLocalDetailObjectCollectionType const *, float)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDF720 | `void * CMovableResource::`scalar deleting dtor'(unsigned int)` | `void * CLocalDetailPrimitiveBase::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x00BDFD60 | `void * CLocalDetailPrimitiveMesh_scalar_deleting_destructor(CLocalDetailPrimitiveMesh *...` | `void * CLocalDetailPrimitiveMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0098ABF0 | `CShaderRenderManager::~CShaderRenderManager(void)` | 0x0098DE90 |
| 0x0099A2F0 | `CBaseClassNonCopyable::CBaseClassNonCopyable(void)` | 0x009E2E30 |
| 0x00B71880 | `CEngineWaterRenderer::~CEngineWaterRenderer(void)` | 0x00B7EE60 |
| 0x00BD9ED0 | `CEngineLandscapeMemoryManager::~CEngineLandscapeMemoryManager(void)` | 0x00BDAF60 |
| 0x00BDAF60 | `void * CEngineLandscapeMemoryManager::`vector deleting dtor'(unsigned int)` | 0x00BDAEC0 |
| 0x0129B3D0 | `const CVertexShader::`vftable'` | 0x00A63020 |

**Not a plain rename.** These rows were landed with small local classes. Their class tables had one or two slots where Fable.exe has up to ten, or named functions that do not exist. A call through a missing slot would read the bytes behind the table. The kit has 75 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F598 | `CEnginePrimitiveHandle` | 1 | 1 | 0, 1 | 1 | 0 | 0x00BDFB50 0x00BDFD60 0x00BFAA80 0x00BFAAE0 0x00BFAC70 0x00BFBC50 0x00BFBD80 |
| 0x0129A030 | `CShaderBase` | 3 | 1, 3 | 0, 1 | 3 | 0 | 31 rows |
| 0x0129A054 | `CPixelShader` | 3 | 1, 3 | 0, 1 | 3 | 0 | 17 rows |
| 0x0129A064 | `CSimpleMemoryPool` | 1 | 1 | 0 | 1 | 0 | 0x0098ABF0 0x0098DE90 |
| 0x0129A080 | `CShaderRenderManager` | 1 | 1 | 0 | 1 | 0 | 0x0098ABF0 0x0098DE90 |
| 0x0129B3D0 | `CVertexShader` | 3 | 1, 3 | 0, 1 | 3 | 0 | 23 rows |
| 0x0129B400 | `CRenderManager` | 1 | - | - | 1 | 0 | 0x009C0E50 |
| 0x0129B860 | `CMovableResource` | 4 | 1, 3, 4 | 0, 1 | 4 | 0 | 23 rows |
| 0x0129B874 | `CFailedAllocationHandler` | 2 | 1, 2 | 0 | 2 | 0 | 0x009D5140 0x00BD9ED0 0x00BDAEC0 0x00BDAF60 |
| 0x0129B9B0 | `CVertexShaderConstantLayoutEmpty` | 2 | 1 | 1 | 2 | 0 | 0x009E1690 |
| 0x0129BA08 | `CVertexBufferBase` | 5 | 1, 5 | 0, 1 | 5 | 0 | 17 rows |
| 0x0129BA20 | `CVertexBufferWin32` | 5 | 1, 2, 5 | 0, 1, 2 | 5 | 0 | 18 rows |
| 0x0129BA38 | `CFontManager` | 1 | - | - | 1 | 0 | 0x009E2E30 |
| 0x0129D58C | `CPixelShaderData` | 1 | 1 | 0, 1 | 1 | 0 | 0x00A5EC40 0x00A5ED00 |
| 0x0129DA50 | `CVertexShaderData` | 1 | 1 | 0, 1 | 1 | 0 | 0x00A62FC0 0x00A63020 0x00A630D0 |
| 0x0129EF2C | `CIndexBuffer` | 4 | 1, 2, 4 | 0, 1, 2 | 4 | 0 | 0x00AC1EC0 0x00AC2010 0x00AC2070 0x00B625E0 0x00B73760 0x00BB99A0 0x00BC14E0 0x00BC2280 |
| 0x012A3364 | `CEngineWaterRenderer` | 14 | 14 | 1 | 14 | 0 | 0x00B73760 |
| 0x012A56B0 | `CParticleSimulationRenderData` | 2 | 2 | 0, 1 | 2 | 0 | 0x00BB1DB0 0x00BB63A0 0x00BB6520 |
| 0x012A56BC | `CEngineParticleSimulationRenderData` | 2 | 1, 2 | 0 | 2 | 0 | 0x00BB1DB0 0x00BB63A0 0x00BB6520 |
| 0x012A7CA8 | `CEngineLandscapeMemoryManager (for CMovableResource)` | 4 | 4 | 1 | 4 | 0 | 0x00BD9ED0 0x00BDAEC0 0x00BDAF60 |
| 0x012A7CBC | `CEngineLandscapeMemoryManager (for CFailedAllocationHandler)` | 2 | 2 | 1 | 2 | 0 | 0x00BD9ED0 0x00BDAEC0 0x00BDAF60 |
| 0x012A7DB0 | `CLocalDetailPrimitiveBase` | 10 | 1, 3 | 1, 2 | 10 | 0 | 0x00BDFB50 0x00BDFD60 0x00BFAA80 0x00BFAC70 0x00BFBC50 0x00BFBD80 |
| 0x012A7E04 | `CLocalDetailPrimitiveMesh` | 10 | 1 | 1 | 10 | 0 | 0x00BDFB50 0x00BDFD60 |
| 0x012A8014 | `CLandscapeBackgroundSubNodeBase` | 9 | 3 | 1 | 9 | 0 | 0x00BE5E70 0x00BE5FA0 0x00BE8E60 |
| 0x012A803C | `CLandscapeBackgroundPatch` | 9 | 1, 3 | 1, 2 | 9 | 0 | 0x00BE5E70 0x00BE5FA0 0x00BE8E60 |
| 0x012A81A0 | `?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02` | 5 | 1 | 0 | 5 | 0 | 0x00BF3250 |
| 0x012A82AC | `CLocalDetailPrimitiveRepeatedMesh` | 10 | 1 | 0, 1 | 10 | 0 | 0x00BFAA80 0x00BFAAE0 0x00BFBC50 |
| 0x012A82D8 | `CLocalDetailPrimitiveMeshZSpriteBatch` | 10 | 1, 3 | 1, 2 | 10 | 0 | 0x00BFAC70 0x00BFBD80 |

**Renamed homes.** 15 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00987E20 | `??1CPixelShader@@QAE@XZ` | `??1CPixelShader@@UAE@XZ` |
| 0x0098DE90 | `?ScalarDeletingDestructor@CShaderRenderManager@@QAEPAXI@Z` | `??_GCShaderRenderManager@@UAEPAXI@Z` |
| 0x009BE1E0 | `??1CVertexShader@@QAE@XZ` | `??1CVertexShader@@UAE@XZ` |
| 0x009E27E0 | `??0CVertexBufferBase@@QAE@XZ` | `??0CVertexBufferBase@@IAE@XZ` |
| 0x00A5ED00 | `??_GCPixelShaderData@@UAEPAXI@Z` | `??_GCPixelShaderData@@EAEPAXI@Z` |
| 0x00A62FC0 | `??0CVertexShaderData@@QAE@PAX0JJJ@Z` | `??0CVertexShaderData@@AAE@PAUIDirect3DVertexDeclaration9@@PAUIDirect3DVertexShader9@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@3@Z` |
| 0x00A63020 | `??0CVertexShaderConstructorView@@QAE@PBUCShaderBytecodeArray@@PBUD3DVertexElement@@PBX2@Z` | `??0CVertexShader@@AAE@ABV?$CArray@K@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@2@Z` |
| 0x00A630D0 | `??_GCVertexShaderData@@UAEPAXI@Z` | `??_GCVertexShaderData@@EAEPAXI@Z` |
| 0x00B6D6A0 | `?SetEffectQuality@CEngineWaterRenderer@@QAE_NPBUCEffectQualitySettings_00b6d6a0@@@Z` | `?SetEffectQuality@CEngineWaterRenderer@@UAE_NABVCEngineVideoOptionsDef@@@Z` |
| 0x00B7EE60 | `?ScalarDeletingDestructor@CEngineWaterRenderer@@QAEPAXI@Z` | `??_GCEngineWaterRenderer@@UAEPAXI@Z` |
| 0x00BDAEC0 | `?Override_00bdaf60@CMulti_00bdaf60@@W3AEXXZ` | `??_ECEngineLandscapeMemoryManager@@W3AEPAXI@Z` |
| 0x00BDAF60 | `?CEngineLandscapeMemoryManager_scalar_deleting_destructor@@YIPAXPAVCEngineLandscapeMemoryManager@@HI@Z` | `??_GCEngineLandscapeMemoryManager@@UAEPAXI@Z` |
| 0x00BDF6D0 | `?RenderUpdate@CLocalDetailPrimitiveBase@@QAEXHHHHH@Z` | `?RenderUpdate@CLocalDetailPrimitiveBase@@UAEXABVCEngineCamera@@_NKPBVCLocalDetailObjectCollectionType@@M@Z` |
| 0x00BDF720 | `??_GCMovableResource@@UAEPAXI@Z` | `??_GCLocalDetailPrimitiveBase@@UAEPAXI@Z` |
| 0x00BDFD60 | `?CLocalDetailPrimitiveMesh_scalar_deleting_destructor@@YIPAXPAUCLocalDetailPrimitiveMesh@@HI@Z` | `??_GCLocalDetailPrimitiveMesh@@UAEPAXI@Z` |

**Deleting destructors.** 5 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0098DE90 0x00A5ED00 0x00A630D0 0x00BDAF60 0x00BDFD60. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00987D10 | CShaderBase | none |
| 0x00987E20 | CPixelShader CPixelShaderData CShaderBase | none |
| 0x0098A9A0 | CPixelShader CPixelShaderData CShaderBase | CNameIndexMap CShaderRenderManager IDirect3DDevice9 IDirect3DDevice9Vtbl |
| 0x0098ABF0 | CPixelShader CPixelShaderData CShaderBase | CArray CBaseClassNonCopyable CIndexedArray_CCharString CPODArray CShaderRenderManager CSimpleMemoryPool CVertexShaderConstantLayout __false_type allocator |
| 0x0098C3D0 | CPixelShader CPixelShaderData CShaderBase | none |
| 0x0098DE90 | CShaderRenderManager | none |
| 0x009BE1E0 | CShaderBase CVertexShader CVertexShaderData | none |
| 0x009C1AE0 | CShaderBase CVertexShader CVertexShaderData | none |
| 0x009C2FD0 | CShaderBase CVertexShader CVertexShaderData | C2DBoxF CQuickDrawTriInfo CRGBColour CRenderManager2D CRenderManagerCore CRenderStateManager CShaderDataBank CTVertexRHWColSpecTex1 CTexture CWideString _STLP_alloc_proxy _Vector_base __false_type allocator vector |
| 0x009D5110 | CMovableResource | none |
| 0x009D5140 | CFailedAllocationHandler | none |
| 0x009E1690 | CVertexShaderConstantLayout CVertexShaderConstantLayoutEmpty | none |
| 0x009E27E0 | CBaseClassNonCopyable CVertexBufferBase CVertexCompressionParams | none |
| 0x009E2E30 | CBaseObject CVertexBufferBase CVertexBufferWin32 CVertexCompressionParams | CArray CBankFile CBasicStringChar CCharString CCharStringData CFontDataBank CFontManager CStreamingFontDataBank CSymbolMap |
| 0x00A5D510 | CCharString CShaderBase CVertexShader CVertexShaderData | CBankFile CShaderBankEntry CShaderDataBank CShaderResource |
| 0x00A5D620 | CCharString CPixelShader CRefCount CShaderBase CShaderData CShaderDataRoot | CBankFile CShaderBankEntry CShaderDataBank CShaderRenderManager CShaderResource |
| 0x00A5EC40 | CBaseClassNonCopyable CPixelShaderData | none |
| 0x00A5ECB0 | CCharString CPixelShader CPixelShaderData CShaderBase | none |
| 0x00A5ED00 | CPixelShaderData IDirect3DPixelShader9 | none |
| 0x00A62FB0 | CVertexShader | none |
| 0x00A62FC0 | CBaseClassNonCopyable CVertexShaderData CVertexShaderDataBase | none |
| 0x00A63020 | CBaseClassNonCopyable CShaderBase CShaderBytecodeArray CVertexShaderConstructorView CShaderDisplayView CSystemManager CVertexShaderData D3DShaderDevice D3DShaderDeviceMethods | none |
| 0x00A630D0 | CVertexShaderData IUnknownRetail | none |
| 0x00AC1EC0 | CIndexBuffer | none |
| 0x00AC2010 | CIndexBuffer CSystemManager IDirect3DDevice_Retail SRenderDevice_Retail | none |
| 0x00AC2070 | CIndexBuffer CMovableResource | none |
| 0x00B38590 | CRefCountedShader_00bc9a00 CShaderBase CVertexShader | CBaseClassNonCopyable CCountedPointer_00b38590 CEnginePrimitiveManagerOcclusionBase SCountBlock_00b38590 |
| 0x00B6BB10 | CVertexShader CVertexShaderData | __false_type |
| 0x00B6C120 | CShaderBase CVertexShader CVertexShaderData | _STLP_alloc_proxy _Vector_base __false_type allocator vector |
| 0x00B6C5D0 | CShaderBase CVertexShader CVertexShaderData | _STLP_alloc_proxy _Vector_base __false_type allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag output_iterator_tag random_access_iterator_tag vector |
| 0x00B6CBD0 | CShaderBase CVertexShader CVertexShaderData | _STLP_alloc_proxy _Vector_base allocator vector |
| 0x00B6D6A0 | CEffectQualitySettings_00b6d6a0 CEngineWaterRenderer | none |
| 0x00B7EE60 | CEngineWaterRenderer | none |
| 0x00BA8C70 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CEnginePrimitiveManagerOcclusionBase CEnginePrimitiveManagerStaticMeshesBase |
| 0x00BB1900 | CPixelShader CPixelShaderObject CShaderBase CVertexShader CVertexShaderObject | CBaseClassNonCopyable CEnginePrimitiveManager2DSprites |
| 0x00BB63A0 | CBaseClassNonCopyable CEngineParticleSimulationRenderData CVertexBufferBase CVertexBufferWin32 CVertexCompressionParams | none |
| 0x00BB6520 | CBaseClassNonCopyable CEngineParticleSimulationRenderData CParticleSimulationRenderData CVertexBufferBase CVertexBufferWin32 CVertexCompressionParams | none |
| 0x00BB99A0 | CBaseClassNonCopyable CIndexBuffer CMovableResource CPixelShader CPixelShaderData CShaderBase CVertexBufferWin32 CVertexShader CVertexShaderData | CEnginePrimitiveManagerParticleDecalGroup |
| 0x00BC2280 | CBaseClassNonCopyable CIndexBuffer CMovableResource CPixelShader CPixelShaderData CShaderBase CVertexBufferWin32 CVertexShader CVertexShaderData | CEnginePrimitiveManagerParticleSpriteGroup |
| 0x00BC9A00 | CRefCountedShader_00bc9a00 CShaderBase CVertexShader | CBaseClassNonCopyable CEnginePrimitiveManagerLines |
| 0x00BD7EF0 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CEnginePrimitiveManagerAnimatedMeshesBase CEnginePrimitiveManagerOcclusionBase |
| 0x00BD9ED0 | CEngineLandscapeMemoryManager CFailedAllocationHandler CMovableResource _List_base _List_node _List_node_base _STLP_alloc_proxy allocator list | none |
| 0x00BDAEC0 | CFirstBase CMulti_00bdaf60 CSecondBase | none |
| 0x00BDAF60 | CEngineLandscapeMemoryManager | none |
| 0x00BDF6D0 | CLocalDetailPrimitiveBase | none |
| 0x00BDF720 | CMovableResource | none |
| 0x00BDFB50 | C3DBoundingBox C3DBoundingSphere CEnginePrimitiveHandle CIVCountedPointer CLocalDetailPrimitiveBase CLocalDetailPrimitiveMesh CMatrix3x4 CMovableResource | none |
| 0x00BDFD60 | CLocalDetailPrimitiveMesh | none |
| 0x00BE5E70 | CLandscapeBackgroundPatch CPatchTesselationEdgeStrip | none |
| 0x00BE5FA0 | CLandscapeBackgroundPatch CMovableResource CPatchTesselationEdgeStrip | none |
| 0x00BE8E60 | C3DBoundingBox C3DBoundingSphere CBaseClassNonCopyable CEdgeStipVertexArray CEngineLandscapeMemoryManager CEnginePrimitiveHandle CFailedAllocationHandler CIVCountedPointer CLandscapeBackgroundPatch CLandscapeBackgroundSubNodeBase CLocalDetailPrimitiveBase CMovableResource CPatchTesselationEdgeStrip | none |
| 0x00BF3250 | CBaseClassNonCopyable CEngineDynamic3DResource CVertexBufferBase CVertexBufferWin32 CVertexCompressionParams | none |
| 0x00BFAA80 | C3DBoundingBox C3DBoundingSphere CEnginePrimitiveHandle CIVCountedPointer CLocalDetailPrimitiveBase CLocalDetailPrimitiveRepeatedMesh CMatrix3x4 CMovableResource | none |
| 0x00BFAAE0 | C4DVector CAddMeshDesc CAddPrimitiveDesc CEngineLandscapeMemoryManager CEnginePersistentPrimitiveBase CEnginePrimitiveHandle CIVCountedPointeeBase CIVPrimitivePointer CLocalDetailPrimitiveBase CLocalDetailPrimitiveMeshZSpriteBatch CLocalDetailPrimitiveRepeatedMesh CLocalDetailRenderer CMovableResource CObject | none |
| 0x00BFAC70 | C3DBoundingBox C3DBoundingSphere CEnginePrimitiveHandle CIVCountedPointer CLocalDetailPrimitiveBase CLocalDetailPrimitiveMeshZSpriteBatch CMovableResource | none |
| 0x00BFBC50 | CEngineLandscapeMemoryManager CLocalDetailPrimitiveBase CLocalDetailPrimitiveRepeatedMesh CMovableResource | none |
| 0x00BFBD80 | C3DBoundingBox C3DBoundingSphere CBaseClassNonCopyable CEdgeStipVertexArray CEngineLandscapeMemoryManager CFailedAllocationHandler CLandscapeBackgroundSubNodeBase CLocalDetailPrimitiveBase CLocalDetailPrimitiveMeshZSpriteBatch CMovableResource CPatchTesselationEdgeStrip | none |

**New headers** (one class each):

- engine/CLocalDetailPrimitiveMesh.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CEngineParticleSimulationRenderData.h | FABLE_RETAIL_CENGINEPARTICLESIMULATIONRENDERDATA_IMPLICIT_DTOR | the destructor is left to the compiler, as the type records of the PDBs have it | 0x00BB63A0 0x00BB6520 |
| engine/CFailedAllocationHandler.h | FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE | the empty destructor in the class; Fable.exe expands it | 0x009D5140 0x00BD9ED0 |
| engine/CLandscapeBackgroundPatch.h | FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_CTOR | the declaration of the constructor | 0x00BE5E70 0x00BE5FA0 |
| engine/CLocalDetailPrimitiveMeshZSpriteBatch.h | FABLE_RETAIL_CLOCALDETAILPRIMITIVEBASE_TABLE | the class with its whole virtual list, as the class table in Fable.exe | 0x00BDFB50 0x00BFAA80 0x00BFAAE0 0x00BFAC70 |
| engine/CLocalDetailPrimitiveMeshZSpriteBatch.h | FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_TABLE | the class with its whole virtual list, as the class table in Fable.exe | 0x00BFAC70 |
| engine/CLocalDetailPrimitiveRepeatedMesh.h | FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_DELETE | the class's own `operator delete` | 0x00BFAA80 0x00BFAAE0 |
| engine/CParticleSimulationRenderData.h | FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_CTOR_INLINE | the default constructor 0x00BB1DB0 with its body, in the class | 0x00BB63A0 |
| engine/CPatchTesselationEdgeStrip.h | FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_CTOR_DECL | the constructor is declared and not written in the class | 0x00BE5E70 0x00BE5FA0 |
| engine/CPixelShader.h | FABLE_RETAIL_CPIXELSHADERDATA_DTOR_BODY | the body of the private destructor | 0x00A5EC40 |
| engine/CPixelShader.h | FABLE_RETAIL_CPIXELSHADER_CREATE_CTOR | the declaration of the constructor 0x00A5ECB0 | 0x0098A9A0 0x00A5EC40 0x00A5ECB0 |
| engine/CPixelShader.h | FABLE_RETAIL_CPIXELSHADER_CTOR_INLINE | the empty constructor in the class | 0x0098ABF0 |
| engine/CPixelShader.h | FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_DATA | the destructor releases through a local copy of `Data`; always expanded, so the deleting destructor of the unit equals its home 0x0098C3D0 | 0x00987E20 0x0098ABF0 0x0098C3D0 0x00A5ECB0 0x00BA8C70 0x00BB1900 0x00BB99A0 0x00BC2280 |
| engine/CVertexBufferBase.h | FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_FULL | the body of the constructor 0x009E27E0 in the class | 18 rows |
| engine/CVertexShader.h | FABLE_RETAIL_CVERTEXSHADERDATA | the class with its members and its private functions | 0x00A63020 |
| engine/CVertexShader.h | FABLE_RETAIL_CVERTEXSHADERDATA_CTOR_DECL | the declaration of the constructor 0x00A62FC0 | 0x00A63020 |
| engine/CVertexShader.h | FABLE_RETAIL_CVERTEXSHADERDATA_DTOR_BODY | the body of the private destructor | 0x00A63020 |
| engine/CVertexShader.h | FABLE_RETAIL_CVERTEXSHADER_CREATE_CTOR | the declaration of the private constructor 0x00A63020 | 0x00A5D510 0x00A63020 |
| engine/CVertexShader.h | FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_DATA | the same for the vertex shader; home 0x009C1AE0 | 16 rows |
| engine/CVertexShaderConstantLayoutEmpty.h | FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUTEMPTY_IMPLICIT_DTOR | the destructor is left to the compiler | 0x009E1690 |

**The destructors 0x00987E20 `CPixelShader::~CPixelShader()` and 0x009BE1E0 `CVertexShader::~CVertexShader()` become pick-any** (`HOME_CHANGE.tsv`, on the MAY list). Both PDBs have them virtual and public; the names at HEAD were not virtual. FableWin.pdb takes both from Engine_landscape.obj, not from the shader files, so they are inline functions of the headers, and Fable.exe expands them in more than 20 functions of other source files each (0x00B36EC0, 0x00B67920, 0x00B71880 and others, found with inline_places.py). About 40 landed objects hold an equal copy of each. The rows now take the body from the header.

**One unit for 0x00A62FC0, 0x00A63020 and 0x00A630D0.** Fable.exe expands the private constructor of `CVertexShaderData` (0x00A62FC0) in the constructor of `CVertexShader` (0x00A63020), and both PDBs have the two in lib_vertex_shader.obj, one directly behind the other. Both now stand in the file of 0x00A63020, in this order; the other two rows are thin rows of it.

**0x00BDF720 is slot 0 of 0x012A7DB0, `CLocalDetailPrimitiveBase`.** At HEAD it had the name of `CMovableResource`'s deleting destructor. That name belongs to 0x009D5110 alone. 0x00BDF720 stores the class table of `CMovableResource`, because the destructor of the derived class has no body of its own. It is a thin row on 0x00BDFB50. **0x00B7EE60** is slot 0 of the water renderer's table 0x012A3364 and a thin row on its destructor 0x00B71880 (see below).

**Three names that `access.py` stops at stay as they are at HEAD.** 1. `??0CShaderBase@@QAE@XZ`: the constructor is protected in both PDBs (`IAE`). 2. `??1CShaderBase@@UAE@XZ`: the destructor is protected (`MAE`). 3. `??_GCShaderBase@@UAEPAXI@Z`: the deleting destructor is protected (`MAEPAXI`). engine/CShaderBase.h declares them public, and more than fifty landed rows outside this kit see that header. They change together, header and all rows, in the kit C_SHADERBASE_1 directly behind this one.

**0x00B7EE60 is a thin row on the destructor's file.** The deleting destructor of `CEngineWaterRenderer` includes the file of the destructor 0x00B71880. The file of the constructor 0x00B73760 emits it too, but its object also holds a copy of `vector<CVertexShader>::_M_insert_overflow` that is 13 bytes longer than 0x00B6C120. That copy stands in 0x00B73760 at HEAD and stays there; this way the kit brings no second one. 0x00B71880 takes the switch `FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE`, so slot 1 of the tables of `CVertexShader` and `CPixelShader` in its object names `CShaderBase::GetDebugName`, the function that stands in Fable.exe's tables. Its own function keeps its bytes.

**0x00B870A0 comes into the kit for two copies.** This landed row, the destructor of `CEngineScreenEffectDisplacementRenderer`, wrote `~CPixelShader` and `~CVertexShader` of its local classes as ordinary functions. They stand under the names the two homes have now, so they would be second strong definitions. The row gets the word `inline` on its three shader destructors; its own function is unchanged, byte for byte.

**The constructor 0x00BB1DB0 `CParticleSimulationRenderData::CParticleSimulationRenderData()`.** The class record of both PDBs flags it as compiler-generated. Its body is written out all the same, as `CParticleSimulationRenderData() { }` in the class, because the class has no `Alloc` factory: only for a class with one may the constructor be left to the compiler. The switch is off by default; 0x00BB63A0 sets it, and 0x00BB1DB0 is a thin row on that file. The object is the same as with the implicit form (18 of 18 parts).

**Not plain renames.** These homes change their signature or their class, each by the PDB line and by the bytes:

| Home | Was | Now |
|---|---|---|
| 0x00A63020 | `CVertexShaderConstructorView`, stand-in types, public | `CVertexShader::CVertexShader(const CArray<unsigned long>&, const _D3DVERTEXELEMENT9*, const CCharString&, const CCharString&)`, private; its caller 0x00A5D510 is in the kit |
| 0x00A62FC0 | `CVertexShaderData(void*, void*, long, long, long)`, public | the PDB signature with the Direct3D pointers and two strings, private |
| 0x00BDF6D0 | `RenderUpdate(int, int, int, int, int)`, not virtual | the virtual `RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float)`, slot 4 of the local detail tables |
| 0x00BDAEC0 | `CMulti_00bdaf60::Override_00bdaf60` | the deleting destructor of `CEngineLandscapeMemoryManager` through its second base, adjustor 4 |
| 0x00B6D6A0 | `SetEffectQuality(const CEffectQualitySettings_00b6d6a0*)`, not virtual, on a local class | the virtual `SetEffectQuality(const CEngineVideoOptionsDef&)`, slot 13 of the water renderer's table 0x012A3364; the flag it reads is `EnableWaterReflection` |

**Homes of other slots.** 0x00A630D0 and 0x00A5ED00 are the deleting destructors of private destructors (`EAE`); 0x009E27E0 is a protected constructor (`IAE`); 0x0098DE90, 0x00BDAF60 and 0x00BDFD60 had made-up names. Callers inside the kit: 0x00A62FC0, 0x00A5EC40, 0x00BDAEC0 and 0x00BD9ED0. No row outside the kit binds an old name.

**Four rows come from kits that are not built yet** (C_SHADERNAMES_1 and C_ENGNAMES_3 of the same account, agreed there): 0x0098ABF0, 0x0098DE90, 0x009E1690 and 0x00BD9ED0, with the homes 0x00BDAF60 and 0x00BDAEC0.

**Deleting destructors of the local detail classes.** Fable.exe calls the class's own `operator delete` there. For `CLocalDetailPrimitiveMesh` it is `operator delete(void*, CMovableResource*)`, 0x00BF9920, called with an owner of 0: the class has two overloads in the PDBs, and the one with a single parameter calls the other. For the other two classes the call of `CEngineLandscapeMemoryManager::FreeVirtual`, 0x00BD9B90, is expanded.

**Abstract classes.** `CMovableResource` and `CFailedAllocationHandler` cannot be made on their own. 0x009D5110 and 0x009D5140 therefore make an object of a small derived class in an anonymous namespace; with its class table VC7.1 writes the deleting destructor of the base. The class is marked "Scaffolding, not retail" in the file.

**The base constructor 0x009E27E0 `CVertexBufferBase::CVertexBufferBase()` becomes pick-any** (`HOME_CHANGE.tsv`, on the MAY list). It is protected in the PDBs (`IAE`; the landed spelling was public) and a function of the class body: FableWin.pdb has it in Engine_Landscape_Memory_Manager.obj, while 0x009E2830, which has it expanded, is in lib_font_manager.obj there. So two source files delivered it. Nothing in Fable.exe refers to 0x009E27E0. 0x009E2830 and 0x00A8E160, the constructors of the derived class `CVertexBufferWin32`, do not write the base's table 0x0129BA08: the store of the derived class's table 0x0129BA20 follows and VC7.1 drops the first one. The switch `FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_FULL` gives the class body its four members in the order of the bytes, so the copies in the rows below are the home's bytes. 0x00B73760 and 0x00BC14E0 came into the kit for that reason; their tables of the two shader classes and of the water renderer were wrong too and are whole now.

**0x00BB1DB0 `CParticleSimulationRenderData::CParticleSimulationRenderData()` becomes pick-any** (`HOME_CHANGE.tsv`): it is compiler-generated in Ego_r.pdb and FableWin.pdb, nothing in Fable.exe calls it, and the constructors of the derived class have it expanded. It is a thin row on the unit of 0x00BB63A0, whose object holds the copy. No landed object outside the kit holds one.

**Three landed rows join because of the base constructor of the vertex buffers.** The home 0x009E27E0 takes the PDBs' name `??0CVertexBufferBase@@IAE@XZ`. The objects of 0x00BABB50, 0x00BBA480 and 0x00BDA3D0 already held an unused copy under that name that sets two of the four members. With `FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_FULL` the copies equal the home; the own functions stay byte-equal and keep their names. The thin rows 0x00BAC970, 0x00BBBBA0 and 0x00BBBBC0 include the first two and follow them.

**0x009E2E30 joins for the same base constructor.** `CFontManager`'s constructor kept local copies of `CVertexBufferBase`, `CVertexBufferWin32` and `CVertexCompressionParams`, and its object defined the base constructor under the old public name, with two of the four members. The row now uses engine/CVertexBufferWin32.h, and `CFontManager` has the base that Fable.exe's RTTI gives it, `CBaseClassNonCopyable`; so 0x0099A2F0 has one name in the row. That was the reason the earlier note gave for keeping the local model; the note is gone. The own function stays byte-equal, and the copies of 0x009E27E0, 0x009E2830, 0x009E2890 and 0x009E2B20 in the object equal their homes. This is not a plain rename. The thin row 0x009E3560 includes it and follows. Size and offsets of `CFontManager` in Fable.exe: 0x3C bytes (`push 0x3C` at 0x009A68F9 before the constructor call at 0x009A690E), the four counted pointers at +0x04, +0x0C, +0x14 and +0x1C, `VertexBuffers` +0x24, `CurrentVB` +0x30, `NumberAsyncGlyphsPending` +0x34, `LoadFontGlyphsAsynchronously` +0x38. Ego_r.pdb has 0x40 bytes and the last three members four bytes later, because its `CArray` has 16 bytes and that of Fable.exe 12; the row keeps the offsets of Fable.exe.

**0x009C2FD0 no longer writes a constructor.** The file of `~CRenderManager2D` defined the constructor 0x009D9A30 with an empty body, only to make the compiler write the destructor. That false body stood under the home's own name. It is replaced by an unused function that calls the destructor (marked as scaffolding); the constructor is only declared. The own function stays byte-equal.

**0x009C0E50 and 0x00BFAAE0 join for a copy that differed.** 0x009C0E50 (`CDisplayManager::Init`) held an unused copy of `~CRenderManager2D` that was not the function 0x009C2FD0; its local class now declares the destructor, and the copy is gone. The local `CRenderManager` no longer declares a destructor, because both PDBs mark it compiler-generated; the copy of its deleting destructor 0x009C3100 now calls `~CRenderManager2D` 0x009C2FD0, as in Fable.exe, and not a `~CRenderManager` that does not exist there. 0x00BFAAE0 (`~CLocalDetailPrimitiveRepeatedMesh`) used a copy of the deleting destructor 0x00BFBC50 that called the global `operator delete`, where Fable.exe calls the class's own. The row now takes all its classes from the shared headers, as 0x00BFAA80 does (not a plain rename), and the copy equals its home. Gone from it are the local `CIVCountedPointeeBase`, `CEnginePersistentPrimitiveBase`, `CIVPrimitivePointer`, `CEnginePrimitiveHandle`, `CMovableResource`, `CLocalDetailPrimitiveBase`, `CLocalDetailPrimitiveRepeatedMesh`, `CLocalDetailPrimitiveMeshZSpriteBatch`, `CLocalDetailRenderer`, `CAddMeshDesc`, `CAddPrimitiveDesc`, `C4DVector` and `CEngineLandscapeMemoryManager`; no local class stays. Both own functions stay byte-equal.

**Three homes are also called by their `??_E` name.** 0x009D9A30 binds `??_ECShaderBase` (0x00987D10) and `??_ECVertexShader` (0x009C1AE0), 0x00B33B50 binds `??_ECPixelShader` (0x0098C3D0). The compiler writes `??_E` where a class table or an array delete needs the vector form, and the linker takes `??_G` for it when no `??_E` exists. It is the same function under the compiler's second name, not another spelling.

**Order with C_PERSTAB_1.** This kit changes engine/CFailedAllocationHandler.h behind a switch that is off by default; a row of C_PERSTAB_1 includes that header without the switch. The two kits may land in either order.

**11 landed rows run with the kit.** 0x009E2B20, 0x009E3560, 0x00B56690, 0x00B8EBC0, 0x00B8F930, 0x00BAC970, 0x00BB1DF0, 0x00BB9980, 0x00BBBBA0, 0x00BBBBC0 and 0x00BC2260 are thin rows of files that the kit changes (0x009E2830, 0x009E2E30, 0x00B52250, 0x00B8DCD0, 0x00B8D780, 0x00BABB50, 0x00BB1DB0, 0x00BB6E00, 0x00BBA480, 0x00BBA480, 0x00BC14E0). Their own texts stay as they are, and their functions keep Fable.exe's bytes. So the checks below count 86 rows, not 75.

**CORRECTION, 2026-12-27, after the landing (b63de6329e): one test changes, that of 0x00A62FB0.** It uses engine/CVertexShader.h in place of a class of its own and checks slots 0, 1 and 2 of the class table. The next paragraph says that none changes.

**Tests.** No test changes. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00987D10, 0x00987E20, 0x0098A9A0, 0x0098ABF0, 0x0098C3D0, 0x009BE1E0, 0x009C1AE0, 0x009C2FD0, 0x009D5110, 0x009D5140, 0x009E1690, 0x009E27E0, 0x009E2E30, 0x00A5D510, 0x00A5D620, 0x00A5EC40, 0x00A5ECB0, 0x00A62FB0, 0x00A62FC0, 0x00A63020, 0x00AC1EC0, 0x00AC2010, 0x00AC2070, 0x00B38590, 0x00B6BB10, 0x00B6C120, 0x00B6C5D0, 0x00B6CBD0, 0x00B71880, 0x00B73760, 0x00BA8C70, 0x00BB1900, 0x00BB63A0, 0x00BB6520, 0x00BB99A0, 0x00BC14E0, 0x00BC2280, 0x00BC9A00, 0x00BD7EF0, 0x00BD9ED0, 0x00BDAEC0, 0x00BDF720, 0x00BDFB50, 0x00BE5E70, 0x00BE5FA0, 0x00BE8E60, 0x00BF3250, 0x00BFAA80, 0x00BFAAE0, 0x00BFAC70, 0x00BFBC50, 0x00BFBD80.
- Slot names against the homes: all 1072 slots of the 40 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x009E2E30: `?DeleteData@?$CCountedPointer@VCFontDataBank@@@@SIXPAX@Z` (home 0x009E2960, 8 bytes)
  - 0x009E2E30: `?DeleteData@?$CCountedPointer@VCStreamingFontDataBank@@@@SIXPAX@Z` (home 0x009E2970, 8 bytes)
  - 0x009E2E30: `?DeleteData@?$CCountedPointer@VCSymbolMap@@@@SIXPAX@Z` (home 0x009B0E90, 8 bytes)
  - 0x00B73760: `?_M_insert_overflow@?$vector@VCVertexShader@@V?$allocator@VCVertexShader@@@std@@@std@@IAEXPAVCVertexShader@@ABV3@ABU__false_type@2@I_N@Z` (home 0x00B6C120, 265 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?push_back@?$vector@JV?$allocator@J@std@@@std@@QAEXABJ@Z` (home 0x00485FF3) in 0x0098A9A0
  - `?ReleaseData@?$CCountedPointer@VCFontDataBank@@@@QAEXXZ` (home 0x009E29C0) in 0x009E2E30
  - `?ReleaseData@?$CCountedPointer@VCVertexBufferWin32@@@@QAEXXZ` (home 0x00B8E770) in 0x00B8DCD0

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0099A2F0: 0x005177E0, 0x006B4900, 0x009D58D0.
Two of the tables stay faulty in rows outside this kit. 0x0129B874 (`CFailedAllocationHandler`): 0x009FC5C0 and 0x009FC700, which come with the resource list. 0x0129B860 (`CMovableResource`): 0x00A4EE10 comes with the 3D animations; 0x00BB6730, 0x00BBBBC0, 0x00BC5420, 0x00BDDE80 and 0x00BDDFB0 come with the primitive managers and the cloth renderer. The manager classes around the shaders in 0x00BA8C70, 0x00BB1900, 0x00BB99A0 and 0x00BC2280 are still local classes; they write no class table of their own.

- `~CLocalDetailPrimitiveMesh` 0x00BDFD80: both PDBs mark it compiler-generated, but the new header engine/CLocalDetailPrimitiveMesh.h declares it. The deleting destructor 0x00BDFD60 calls it, and its home is a landed row that writes it by hand with local classes, a strong symbol; an undeclared one would be a second, pick-any body beside it. That row goes back to the compiler's form later, and the declaration goes then.
- `CDisplayManager::InitVirtualPixels` 0x009BE980 is private in the PDBs and public in its landed row, in the header and in 0x009C0E50; the same at HEAD.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 86.
- Behaviour tests (`logs/kit_tests.log`): 86 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 86 rows pass, 0 stop.
- Call targets (step 4c): C_SHADERTAB_1: 1441 references, 0 BAD, 0 BAD VALUE, 8 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SHADERTAB_1: 86 rows read, 134 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 86 row objects, 0 clashes; 51 new self names, 742 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 1: in 0x00BC14E0 the copy of the deleting destructor 0x00BC2280 calls `??1CEnginePrimitiveManager@@UAE@XZ`, where Fable.exe calls 0x0099A300 (`??1CBaseClassNonCopyable@@MAE@XZ`); the same at HEAD.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SHADERTAB_1 renamed homes 48 call sites 234 groups to look at 13
- Local classes (`local_models.py`): 75 sources, 0 new models, nothing to review.
- Access letters against the PDBs (`access.py`): 911 names, 4 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on these files (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 8 homes, 0x00987E20, 0x0098DE90, 0x009BE1E0, 0x009E27E0, 0x00B7EE60, 0x00BB1DB0, 0x00BDAF60, 0x00BDFD60, go from strong to pick-any: 4 deleting destructors, 4 with the reason in HOME_CHANGE.tsv (0x00987E20, 0x009BE1E0, 0x009E27E0, 0x00BB1DB0).
- Full gate, all steps, on this stage: GATES_PASS on dc255fa2aa (`logs/land_check.log`).

## Landing

- Queue subject: land: shader classes, vertex buffers and local detail primitives write whole class tables, 75 rows
- Body: The constructors and destructors of the shader classes, the vertex and index buffers, the landscape patch and the local detail primitives stand on the shared headers, and the class tables they write have all slots of Fable.exe.
