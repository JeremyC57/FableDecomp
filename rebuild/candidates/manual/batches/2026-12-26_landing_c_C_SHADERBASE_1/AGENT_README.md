# C_SHADERBASE_1: the common base of the shader classes gets its protected constructor and destructor, 83 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

83 rows. 5 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SHADERBASE_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00987D10 | `void * CShaderBase::`scalar deleting dtor'(unsigned int)` | `void * CShaderBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B6C980 | `int CLandscapePatchTesselator_GetSizeOfVertex(void)` | `long CLandscapePatchTesselator::GetSizeOfVertex(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B6CA10 | `unsigned long CEngineLandscapeRenderer::PeekSceneFilterFlags(void) const` | `unsigned long CEngineLandscapeRenderer::PeekSceneFilterFlags(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B6CAB0 | `void * CEngineLandscapeRenderer::ScalarDeletingDestructor(unsigned int)` | `void * CEngineLandscapeRenderer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B6CCF0 | `void CLandscapePatchTesselator_Methods::SetBridgeVertexBufferSize(long)` | `void CLandscapePatchTesselator::SetBridgeVertexBufferSize(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00B67920 | `CEngineLandscapeRenderer::~CEngineLandscapeRenderer(void)` | 0x00B6CAB0 |
| 0x00B6CD10 | `void std::vector<CTVertexLandscapeBackground>::resize(unsigned int, CTVertexLandscapeBackground const &)` | 0x00B6CCF0 |

**Not a plain rename.** `CShaderBase` had a public destructor in engine/CShaderBase.h and in ten local classes. The function 0x00987D10, slot 0 of the class table 0x0129A030, therefore had the name `??_GCShaderBase@@UAEPAXI@Z`, which is in no program database. The kit has 83 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F84C | `CSurface` | 1 | 1 | 0, 1 | 1 | 0, 1 | 0x00B5A0D0 0x00B5A1D0 0x00B5FAB0 0x00B86C00 0x00B870A0 0x00B891B0 0x00B898D0 |
| 0x0129A030 | `CShaderBase` | 3 | 3 | 0 | 3 | 0 | 80 rows |
| 0x0129A054 | `CPixelShader` | 3 | 3 | 0, 1, 2 | 3 | 0 | 51 rows |
| 0x0129B3D0 | `CVertexShader` | 3 | 3 | 0, 1 | 3 | 0 | 68 rows |
| 0x0129B860 | `CMovableResource` | 4 | 4 | 0 | 4 | 0 | 17 rows |
| 0x0129C800 | `CRenderTarget` | 1 | 1 | 0, 1 | 1 | 0, 1 | 0x00B5A1D0 0x00B5FAB0 0x00B86C00 0x00B891B0 |
| 0x0129EF2C | `CIndexBuffer` | 4 | 4 | 0 | 4 | 0 | 17 rows |
| 0x012A2B54 | `CEngineLandscapeRenderer` | 13 | 13 | 0 | 13 | 0 | 0x00B67920 0x00B69000 0x00B6CAB0 |

**Renamed homes.** 5 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00987D10 | `??_GCShaderBase@@UAEPAXI@Z` | `??_GCShaderBase@@MAEPAXI@Z` |
| 0x00B6CAB0 | `?ScalarDeletingDestructor@CEngineLandscapeRenderer@@QAEPAXI@Z` | `??_GCEngineLandscapeRenderer@@UAEPAXI@Z` |
| 0x00B6CA10 | `?PeekSceneFilterFlags@CEngineLandscapeRenderer@@QBEKXZ` | `?PeekSceneFilterFlags@CEngineLandscapeRenderer@@UBEKXZ` |
| 0x00B6C980 | `?CLandscapePatchTesselator_GetSizeOfVertex@@YIHXZ` | `?GetSizeOfVertex@CLandscapePatchTesselator@@EAEJXZ` |
| 0x00B6CCF0 | `?SetBridgeVertexBufferSize@CLandscapePatchTesselator_Methods@@QAEXJ@Z` | `?SetBridgeVertexBufferSize@CLandscapePatchTesselator@@EAEXJ@Z` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00B6CAB0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00B2D1B0 | CShaderBase CVertexShader CVertexShaderData | CCompositeSurfaceCache CEngineComponent CEngineSurfaceCompositionManager CEngineTextureMorph CFailedAllocationHandler CGraphicDataBank CGraphicFrame CGraphicFrameData CIVCountedPointer CManagedTexture CResourceBank CResourceList CTextureManager CWideString _List_base _List_iterator _List_iterator_base _List_node _List_node_base _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st _Vector_base allocator binary_function less list map pair vector |
| 0x00B513B0 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CEngineComponent CEngineWeatherRenderer CEngineWeatherSettings CIndexBuffer CMovableResource CVertexBufferBase CVertexBufferWin32 CVertexCompressionParams |
| 0x00B5A0D0 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | C2DBoxI CEngineColourFilterSettings CEngineComponent CEngineScreenEffectColourFilter CRGBFloatColour CRenderTarget CSurface CTVertexColTex1 |
| 0x00B5C050 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CEngineScreenEffectRadialBlurRenderer |
| 0x00B5EE80 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CEngineScreenEffectGlowRenderer |
| 0x00B621A0 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | C2DVector CEngineComponent CEngineSkyRenderer CIndexBuffer CMovableResource CVertexBufferBase CVertexBufferWin32 CVertexCompressionParams |
| 0x00B6CAB0 | CEngineLandscapeRenderer | none |
| 0x00B6CCF0 | CBridgeVertexBufferMethods CBridgeVertexBufferResult CLandscapePatchTesselator_Methods | none |
| 0x00B870A0 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CEngineComponent CEngineScreenEffectDisplacementRenderer CRenderStateCaptureBlockRetail CRenderTarget CSurface |
| 0x00B8DA80 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CArray CBaseClassNonCopyable CEngineComponent CEngineOcclusionManager CIndexBuffer CMovableResource COccluderFlareEntry CPODArray CVertexBufferWin32 |
| 0x00B999F0 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CEnginePrimitiveManager CEnginePrimitiveManagerOcclusionBase CEnginePrimitiveManagerRepeatedStaticMeshes CEnginePrimitiveRenderUtil CMemoryAllocator |
| 0x00BABE60 | CPixelShader CPixelShaderData CShaderBase CVertexShader CVertexShaderData | CEngineBillboard CEnginePrimitiveManager CEnginePrimitiveManagerOcclusionBase CEnginePrimitiveManagerRepeatedZSprites CEnginePrimitiveRenderUtil CIndexBuffer CMovableResource CVertexBufferBase CVertexBufferWin32 CVertexCompressionParams |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CShaderBase.h | FABLE_RETAIL_CSHADERBASE_PROTECTED | the constructor and the destructor of `CShaderBase`, written with an empty body and protected | 79 rows |
| engine/CVertexShader.h | FABLE_RETAIL_CVERTEXSHADER_UNINITIALISE | the inline function `CVertexShader::Uninitialise` | 0x00B8DA80 |

**The proof.** Ego_r.pdb, Ego_d.pdb and FableWin.pdb have `??_GCShaderBase@@MAEPAXI@Z`; Ego_d.pdb and FableWin.pdb also have `??1CShaderBase@@MAE@XZ` and `??0CShaderBase@@IAE@XZ`. The class records of Ego_r.pdb and FableWin.pdb mark the default constructor and the destructor as written, both protected.

**No landed copy keeps the public letter.** Every landed object that defined a copy of the constructor, the destructor or the deleting destructor of `CShaderBase` is a row of this kit or a thin row of one. After the kit no landed copy of `??0`, `??1` and `??_G` of `CShaderBase` keeps the public letter. The rows set one switch and change in nothing else, except the ones named below.

**The letters, row by row.** The copies of the constructor, the destructor and the deleting destructor of `CShaderBase` in the object of each row, at HEAD and with the kit. `Q` and `U` are public, `I` and `M` are protected; "-" means that the object holds no such copy. The table has the rows whose object holds such a copy; the marked ones are thin rows whose file stays as it is, their parent changes.

| Row | `??0` | `??1` | `??_G` | Note |
|---|---|---|---|---|
| 0x00987D10 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00987E20 | - | UAE -> MAE | UAE -> MAE |  |
| 0x0098A9A0 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x0098ABF0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x0098C3D0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x009BE1E0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x009C1AE0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x009C2FD0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x009D9A30 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00A5D510 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00A5D620 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00A5D720 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00A5EC00 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00A5ECB0 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00A63020 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00B2CB40 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B2D1B0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B2F5D0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B2D1B0, file unchanged |
| 0x00B33AE0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B33B50, file unchanged |
| 0x00B33B50 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B36EC0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B38590 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B38870 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B33B50, file unchanged |
| 0x00B38CC0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B33B50, file unchanged |
| 0x00B38D10 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B33B50, file unchanged |
| 0x00B513B0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B52250 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B56690 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B52250, file unchanged |
| 0x00B5A0D0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B5A1D0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B5C050 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B5C460 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B5EB00 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B5C050, file unchanged |
| 0x00B5EE80 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B5F090 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B5FAB0 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00B61A20 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B5F090, file unchanged |
| 0x00B621A0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B625E0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B66E70 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B621A0, file unchanged |
| 0x00B67920 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B69000 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B6B700 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00B6BAB0 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00B6C120 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00B6C5D0 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00B6CBD0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B71880 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B73760 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00B86C00 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B870A0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B89050 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B86C00, file unchanged |
| 0x00B891B0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B898D0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B8B5B0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B891B0, file unchanged |
| 0x00B8B630 | - | UAE -> MAE | UAE -> MAE | protected until C_PRIMTAB_2, public since |
| 0x00B8C790 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B8B630, file unchanged |
| 0x00B8C7C0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B8B630, file unchanged |
| 0x00B8D780 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B8DA80 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B8F930 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B8D780, file unchanged |
| 0x00B90270 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B91460 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B90270, file unchanged |
| 0x00B999F0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B99D90 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00B9C6D0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B99D90, file unchanged |
| 0x00B9ECE0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BA8C70 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BA9270 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00B9ECE0, file unchanged |
| 0x00BABB50 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BABE60 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BAC970 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BABB50, file unchanged |
| 0x00BAD040 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BB18E0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BAD040, file unchanged |
| 0x00BB1900 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BB5040 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BB6730 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BB5040, file unchanged |
| 0x00BB6E00 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BB9980 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BB6E00, file unchanged |
| 0x00BB99A0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BBA480 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BBBBA0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BBA480, file unchanged |
| 0x00BBBBC0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BBA480, file unchanged |
| 0x00BBEAF0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BBF1A0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BBEAF0, file unchanged |
| 0x00BBF1C0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BBEAF0, file unchanged |
| 0x00BC14E0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BC2260 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BC14E0, file unchanged |
| 0x00BC2280 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BC34D0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BC3C00 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BC34D0, file unchanged |
| 0x00BC3C20 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BC34D0, file unchanged |
| 0x00BC4D90 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BC5400 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BC4D90, file unchanged |
| 0x00BC5420 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BC6B50 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BC7B00 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BC6B50, file unchanged |
| 0x00BC7B20 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BC6B50, file unchanged |
| 0x00BC7E90 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BC9A00 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BCA770 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BCBE80 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BCA770, file unchanged |
| 0x00BCBEA0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BCC5F0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BCD7A0 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BCC5F0, file unchanged |
| 0x00BCD7C0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BCE070 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BCE160 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BCE630 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BCE070, file unchanged |
| 0x00BCFF10 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BD7EF0 | - | UAE -> MAE | UAE -> MAE |  |
| 0x00BD8660 | - | UAE -> MAE | UAE -> MAE | thin row on 0x00BCFF10, file unchanged |
| 0x00A62FB0 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |
| 0x00B6BB10 | QAE -> IAE | UAE -> MAE | UAE -> MAE |  |

**Ten rows lose their local shader classes (not a plain rename).** 0x00B2D1B0, 0x00B513B0, 0x00B5A0D0, 0x00B5C050, 0x00B5EE80, 0x00B621A0, 0x00B870A0, 0x00B8DA80, 0x00B999F0 and 0x00BABE60 had their own `CShaderBase`, `CVertexShader`, `CPixelShader` and shader data classes; they use engine/CVertexShader.h and engine/CPixelShader.h now.

| Row | Local classes that go |
|---|---|
| 0x00B2D1B0 | CShaderBase, CVertexShader, CVertexShaderData |
| 0x00B513B0 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |
| 0x00B5A0D0 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |
| 0x00B5C050 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |
| 0x00B5EE80 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |
| 0x00B621A0 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |
| 0x00B870A0 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |
| 0x00B8DA80 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |
| 0x00B999F0 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |
| 0x00BABE60 | CShaderBase, CVertexShader, CVertexShaderData, CPixelShader, CPixelShaderData |

**0x00B8DA80 `CEngineOcclusionManager::~CEngineOcclusionManager`** called a function `Release` of its local `CVertexShader`. It is `CVertexShader::Uninitialise()`: Ego_d.pdb and FableWin.pdb have it, FableWin.pdb in Engine_Occlusion_Manager.obj, the object of this destructor. Ego_r.pdb lists no function of that name, not even folded under another one: the release build has it expanded everywhere.

**0x00B6CAB0 takes its name.** The object of 0x00B67920 `CEngineLandscapeRenderer::~CEngineLandscapeRenderer` writes the class table 0x012A2B54 and with it the deleting destructor in slot 0. Its own row called that function `ScalarDeletingDestructor`; it is `??_GCEngineLandscapeRenderer@@UAEPAXI@Z` now, a thin row of 0x00B67920.

**Three functions behind the landscape tables.** The class tables 0x012A2B54 (`CEngineLandscapeRenderer`) and 0x012A2B3C (`CLandscapePatchTesselator`), written whole by 0x00B67920 and 0x00B69000, name three functions whose own rows had other names: slot 10 of the first, slots 3 and 4 of the second. 0x00B6CA10 `PeekSceneFilterFlags` was a public function that is not virtual, on a local model of the class. 0x00B6C980 `GetSizeOfVertex` was a free function; it returns `sizeof(CTVertexLandscapeBackground)`, 24 bytes. 0x00B6CCF0 `SetBridgeVertexBufferSize` was a member of a made-up derived class and called a made-up buffer class; it calls `vector<CTVertexLandscapeBackground>::resize` now. All three names, with their access, are in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. They stand on the shared headers now (not a plain rename). With them every slot of both tables has a home; the thin row 0x00B6CAB0 writes the first table and needs that.

**Order.** C_SHADERTAB_1 changed many of these rows and has landed (b63de6329e); this kit is built on its texts.

**Slot 1 of the two shader tables.** Thirteen rows declared an override `GetDebugName` in `CPixelShader` and `CVertexShader`; in Fable.exe slot 1 of both tables (0x0129A054, 0x0129B3D0) is 0x00987CF0, the function of `CShaderBase`. They set `FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE` now, as the other shader rows do: 0x009D9A30 0x00A5D720 0x00A5EC00 0x00B2CB40 0x00B36EC0 0x00B5C050 0x00B5FAB0 0x00B67920 0x00B69000 0x00B891B0 0x00B999F0 0x00B9ECE0 0x00BCFF10. In 0x00A5EC00 the unused copy of the deleting destructor equals 0x0098C3D0 now (`FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_DATA`).

**44 landed rows run with the kit.** 0x0098DE90, 0x00A62FC0, 0x00A630D0, 0x00B2F5D0, 0x00B33AE0, 0x00B38870, 0x00B38CC0, 0x00B38D10, 0x00B56690, 0x00B5EB00, 0x00B61A20, 0x00B66E70, 0x00B7EE60, 0x00B89050, 0x00B8B5B0, 0x00B8B5E0, 0x00B8B600, 0x00B8C790, 0x00B8C7A0, 0x00B8C7C0, 0x00B8F930, 0x00B91460, 0x00B9C6D0, 0x00BA9270, 0x00BAC970, 0x00BB18E0, 0x00BB6710, 0x00BB6730, 0x00BB9980, 0x00BBBBA0, 0x00BBBBC0, 0x00BBF1A0, 0x00BBF1C0, 0x00BC2260, 0x00BC3C00, 0x00BC3C20, 0x00BC5400, 0x00BC7B00, 0x00BC7B20, 0x00BC99E0, 0x00BCBE80, 0x00BCD7A0, 0x00BCE630 and 0x00BD8660 are thin rows of files that the kit changes (0x0098ABF0, 0x00A63020, 0x00A63020, 0x00B2D1B0, 0x00B33B50, 0x00B33B50, 0x00B33B50, 0x00B33B50, 0x00B52250, 0x00B5C050, 0x00B5F090, 0x00B621A0, 0x00B71880, 0x00B86C00, 0x00B891B0, 0x00B8B630, 0x00B8B630, 0x00B8B630, 0x00B8B630, 0x00B8B630, 0x00B8D780, 0x00B90270, 0x00B99D90, 0x00B9ECE0, 0x00BABB50, 0x00BAD040, 0x00BB5040, 0x00BB5040, 0x00BB6E00, 0x00BBA480, 0x00BBA480, 0x00BBEAF0, 0x00BBEAF0, 0x00BC14E0, 0x00BC34D0, 0x00BC34D0, 0x00BC4D90, 0x00BC6B50, 0x00BC6B50, 0x00BC7E90, 0x00BCA770, 0x00BCC5F0, 0x00BCE070, 0x00BCFF10). Their own texts stay as they are, and their functions keep Fable.exe's bytes. So the checks below count 127 rows, not 83.

**Tests.** The tests of 0x00B6CA10, 0x00B6C980 and 0x00B6CCF0 change. Each had its own copy of the function or a local model; it calls the row's own object now and checks the same values as before. No other test changes. Every row's test was run with the new text and passes.

**Comments.** 0x00B6CCF0, 0x00B6CA10 and 0x00B6C980 have new head comments. In 0x00B8DA80 the comment on the body names `CVertexShader::Uninitialise`. In 0x00B2D1B0, 0x00B513B0, 0x00B5C050, 0x00B5EE80 and 0x00BABE60 the notes on local shader classes are gone or say that the classes are the shared ones.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x009D9A30, 0x00A5D720, 0x00A5EC00, 0x00B36EC0, 0x00B5FAB0, 0x00B67920, 0x00B69000, 0x00B9ECE0, 0x00BCFF10; wrong as at HEAD in 0x00B891B0.
- Slot names against the homes: all 1529 slots of the 57 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (1 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00B73760: `?_M_insert_overflow@?$vector@VCVertexShader@@V?$allocator@VCVertexShader@@@std@@@std@@IAEXPAVCVertexShader@@ABV3@ABU__false_type@2@I_N@Z` (home 0x00B6C120, 265 bytes)
  - 0x00B891B0: `??_GCSurface@@UAEPAXI@Z` (home 0x0041C9C0, 30 bytes)
  - 0x00B891B0: `??_GCRenderTarget@@UAEPAXI@Z` (home 0x009FBD00, 48 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?push_back@?$vector@JV?$allocator@J@std@@@std@@QAEXABJ@Z` (home 0x00485FF3) in 0x0098A9A0
  - `?UnInitialise@CGraphicFrame@@QAEXXZ` (home 0x00A00B90) in 0x00B2D1B0
  - `??0CEnginePrimitiveRendererSharedData@@QAE@XZ` (home 0x00B36CE0) in 0x00B36EC0
  - `??1CRenderTarget@@UAE@XZ` (home 0x004979A0) in 0x00B891B0

## 3. Open work

0x00B870A0 keeps its own `CSurface` and `CEngineComponent`, as at HEAD. The class table of `CEnginePrimitiveRendererSharedData` (0x012A1300, written by 0x00B36EC0) is right in address and length; the home of its one slot, 0x00B37410, still has a stand-in name, for a later kit; its text also calls the destructor 0x00B36EC0 by a made-up name, `CEnginePrimitiveRendererSharedData_dtor`. 0x00B5A1D0 keeps its landed name with a parameter `CEngineScreenEffectCaps&`; both PDBs have `??0CEngineScreenEffectColourFilter@@QAE@ABVCEngineInit@@@Z`. Its caller is 0x00B269D2 in 0x00B26360; a job for a name kit. The two hits of `sigchk` are this name and `vector<CTVertexLandscapeBackground>::resize`, whose second parameter is the signature of STLport. The two groups of `callkit` are the made-up name in 0x00B37410 and the call in 0x00B33520, which uses the right name. In 0x00BC14E0 the copy of the destructor of `CEnginePrimitiveManagerParticleSpriteGroup` calls `~CEnginePrimitiveManager`, which has no address in Fable.exe (it calls 0x0099A300 there), as at HEAD: both PDBs mark that destructor compiler-generated, and engine/CEnginePrimitiveManager.h has a switch for it, a job for the kit of the primitive managers.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 127.
- Behaviour tests (`logs/kit_tests.log`): 127 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 127 rows pass, 0 stop.
- Call targets (step 4c): C_SHADERBASE_1: 4485 references, 0 BAD, 0 BAD VALUE, 16 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SHADERBASE_1: 127 rows read, 503 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 127 row objects, 0 clashes; 14 new self names, 129 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 1.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SHADERBASE_1 renamed homes 17 call sites 286 groups to look at 2
- Local classes (`local_models.py`): 83 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1722 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x00B6CAB0, go from strong to pick-any: 1 deleting destructor.
- Full gate, all steps, on this stage: GATES_PASS on 80a01e83bb (`logs/land_check.log`).

## Landing

- Queue subject: land: the common base of the shader classes gets its protected constructor and destructor, 83 rows
- Body: CShaderBase has a written, protected constructor and destructor in the program databases. The deleting destructor 0x00987D10 takes the name with that access, and no landed row defines a copy of the three functions with the public letter any more.
