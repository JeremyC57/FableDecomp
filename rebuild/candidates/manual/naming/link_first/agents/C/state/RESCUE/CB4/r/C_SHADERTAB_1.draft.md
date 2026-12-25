# C_SHADERTAB_1: shader classes, vertex buffers, landscape patch and local detail primitives write whole class tables, 55 landed rows

Account C kit (builder CB4), built from the edits of orders 2 and 3 of the list of faulty class tables, group OTHER: the shader classes, the vertex and index buffers and the local detail primitives. Built at BASESHA. Gated at GATEDSHA. Ten shared headers get opt-in switches, off by default (add-only, no layout changes): engine/CVertexShader.h, engine/CPixelShader.h, engine/CVertexBufferBase.h, engine/CVertexShaderConstantLayoutEmpty.h, engine/CEngineParticleSimulationRenderData.h, engine/CFailedAllocationHandler.h, engine/CLandscapeBackgroundPatch.h, engine/CPatchTesselationEdgeStrip.h, engine/CLocalDetailPrimitiveRepeatedMesh.h and engine/CLocalDetailPrimitiveMeshZSpriteBatch.h. engine/CLocalDetailPrimitiveMesh.h is new; its comment names the PDB records.

**Problem.** These rows were landed with small local classes. Their class tables had one or two slots where Fable.exe has up to ten, or named functions that do not exist.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES

2. **Not plain renames.** These homes change their signature or their class, each by the PDB line and by the bytes:

| Home | Was | Now |
|---|---|---|
| 0x00A63020 | `CVertexShaderConstructorView`, stand-in types, public | `CVertexShader::CVertexShader(const CArray<unsigned long>&, const _D3DVERTEXELEMENT9*, const CCharString&, const CCharString&)`, private; its caller 0x00A5D510 is in the kit |
| 0x00A62FC0 | `CVertexShaderData(void*, void*, long, long, long)`, public | the PDB signature with the Direct3D pointers and two strings, private |
| 0x00BDAF80 | second parameter `long` | `unsigned long` |
| 0x00BDF6D0 | `RenderUpdate(int, int, int, int, int)`, not virtual | the virtual `RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float)`, slot 4 of the local detail tables |
| 0x00BDAEC0 | `CMulti_00bdaf60::Override_00bdaf60` | the deleting destructor of `CEngineLandscapeMemoryManager` through its second base, adjustor 4 |

3. **Homes of other slots.** 0x00A630D0 and 0x00A5ED00 are the deleting destructors of private destructors (`EAE`); 0x009E27E0 is a protected constructor (`IAE`); 0x0098DE90, 0x00BDAF60 and 0x00BDFD60 had made-up names. Callers inside the kit: 0x00A62FC0, 0x00A5EC40, 0x00BDAEC0 and 0x00BD9ED0. No row outside the kit binds an old name.

4. **Four rows come from kits that are not built yet** (C_SHADERNAMES_1 and C_ENGNAMES_3 of the same account, agreed there): 0x0098ABF0, 0x0098DE90, 0x009E1690 and 0x00BD9ED0, with the homes 0x00BDAF60 and 0x00BDAEC0.

5. **Deleting destructors of the local detail classes.** Fable.exe calls the class's own `operator delete` there. For `CLocalDetailPrimitiveMesh` it is `operator delete(void*, CMovableResource*)`, 0x00BF9920, called with an owner of 0: the class has two overloads in the PDBs, and the one with a single parameter calls the other. For the other two classes the call of `CEngineLandscapeMemoryManager::FreeVirtual`, 0x00BD9B90, is expanded.

6. **Abstract classes.** `CMovableResource` and `CFailedAllocationHandler` cannot be made on their own. 0x009D5110, 0x009D5140 and 0x00BDF720 therefore make an object of a small derived class in an anonymous namespace; with its class table VC7.1 writes the deleting destructor of the base. The class is marked "Scaffolding, not retail" in the file.

7. **One new test**: the constructor 0x00A62FB0 has the whole class now, so its object needs the other two functions of the table. The test supplies them and checks what the old one did (size, data pointer, returned object, table reached), and each of the three slots.

8. **0x00BB1DB0 `CParticleSimulationRenderData::CParticleSimulationRenderData()` becomes pick-any** (`HOME_CHANGE.tsv`): it is compiler-generated in Ego_r.pdb and FableWin.pdb, nothing in Fable.exe calls it, and the constructors of the derived class have it expanded. It is a thin row on the unit of 0x00BB63A0, whose object holds the copy. No landed object outside the kit holds one.

9. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x0098DE90 | 0x0098ABF0 |
| 0x00A5ED00 | 0x00A5EC40 |
| 0x00A630D0 | 0x00A62FC0 |
| 0x00BB1DB0 | 0x00BB63A0 |
| 0x00BDAEC0 | 0x00BD9ED0 |
| 0x00BDAF60 | 0x00BD9ED0 |
| 0x00BDFD60 | 0x00BDFB50 |
| 0x00BE8E60 | 0x00BE5FA0 |
| 0x00BFBC50 | 0x00BFAA80 |
| 0x00BFBD80 | 0x00BFAC70 |

10. **45 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CVertexShader.h, fable_compiler.h | 5: 0x009C2FD0 0x00A62FB0 0x00A62FC0 0x00B6C120 0x00B6C5D0 |
| engine/CPixelShader.h | 3: 0x00987E20 0x0098A9A0 0x0098C3D0 |
| engine/CVertexShader.h | 3: 0x009BE1E0 0x009C1AE0 0x00B6BB10 |
| engine/CPixelShader.h, fable_compiler.h, fable_string.h | 3: 0x00A5D620 0x00A5EC40 0x00A5ECB0 |
| engine/CMovableResource.h | 2: 0x009D5110 0x00BDF720 |
| engine/CIndexBuffer.h | 2: 0x00AC1EC0 0x00AC2070 |
| engine/CShaderBase.h, engine/CVertexShader.h, fable_compiler.h | 2: 0x00B38590 0x00BC9A00 |
| engine/CShaderBase.h, engine/CVertexShader.h | 2: 0x00B6CBD0 0x00BD7EF0 |
| engine/CEngineParticleSimulationRenderData.h | 2: 0x00BB63A0 0x00BB6520 |
| engine/CEngineLandscapeMemoryManager.h, engine/CEngineLandscapeRenderer.h, engine/CLandscapeBackgroundPatch.h | 2: 0x00BE5E70 0x00BE5FA0 |
| engine/CShaderBase.h | 1: 0x00987D10 |
| engine/CPixelShader.h, fable_compiler.h | 1: 0x0098ABF0 |
| engine/CFailedAllocationHandler.h | 1: 0x009D5140 |
| engine/CVertexShaderConstantLayoutEmpty.h | 1: 0x009E1690 |
| engine/CVertexBufferBase.h | 1: 0x009E27E0 |
| engine/CVertexShader.h, fable_compiler.h, fable_string.h | 1: 0x00A5D510 |
| engine/CArray.h, engine/IDirect3DDevice9.h, fable_compiler.h, fable_string.h | 1: 0x00A63020 |
| engine/CIndexBuffer.h, engine/IDirect3DDevice9.h | 1: 0x00AC2010 |
| engine/CPixelShader.h, engine/CShaderBase.h, engine/CVertexShader.h | 1: 0x00BA8C70 |
| engine/CPixelShader.h, engine/CShaderBase.h, engine/CVertexShader.h, fable_compiler.h | 1: 0x00BB1900 |
| engine/CIndexBuffer.h, engine/CPixelShader.h, engine/CVertexBufferWin32.h, engine/CVertexShader.h | 1: 0x00BB99A0 |
| engine/CBaseClassNonCopyable.h, engine/CIndexBuffer.h, engine/CMovableResource.h, engine/CPixelShader.h, engine/CShaderBase.h, engine/CVertexBufferWin32.h, engine/CVertexShader.h | 1: 0x00BC2280 |
| engine/CEngineLandscapeMemoryManager.h | 1: 0x00BD9ED0 |
| engine/CShaderConstantRange.h | 1: 0x00BDAF80 |
| engine/CLocalDetailPrimitiveMeshZSpriteBatch.h | 1: 0x00BDF6D0 |
| engine/CLocalDetailPrimitiveMesh.h | 1: 0x00BDFB50 |
| engine/CEngineVertexBufferPool.h, engine/CVertexBufferWin32.h, engine/EVertexType.h | 1: 0x00BF3250 |
| engine/CEngineLandscapeMemoryManager.h, engine/CEngineLandscapeRenderer.h, engine/CLocalDetailPrimitiveRepeatedMesh.h | 1: 0x00BFAA80 |
| engine/CEngineLandscapeMemoryManager.h, engine/CEngineLandscapeRenderer.h, engine/CLocalDetailPrimitiveMeshZSpriteBatch.h | 1: 0x00BFAC70 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB; every new name is (raw search of Ego_r.pdb, Ego_d.pdb and FableWin.pdb). `??0CVertexBufferBase@@IAE@XZ` and `??0CShaderConstantRange@@QAE@JK@Z` stand in Ego_d.pdb and FableWin.pdb, because Ego_r.pdb expands them; all others stand in all three.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. 

**Rows (55)**


**Own functions.** All 55 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** Two of the tables stay faulty in rows outside this kit. 0x0129B874 (`CFailedAllocationHandler`): 0x009FC5C0 and 0x009FC700, which come with the resource list. 0x0129B860 (`CMovableResource`): 0x00A4EE10 comes with the 3D animations; 0x00BB6730, 0x00BBBBC0, 0x00BC5420, 0x00BDDE80 and 0x00BDDFB0 come with the primitive managers and the cloth renderer. The manager classes around the shaders in 0x00BA8C70, 0x00BB1900, 0x00BB99A0 and 0x00BC2280 are still local classes; they write no class table of their own.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: shader classes, vertex buffers and local detail primitives write whole class tables, 55 rows (C_SHADERTAB_1)`
- Body: `The constructors and destructors of the shader classes, the vertex and index buffers, the landscape patch and the local detail primitives stand on the shared headers, and the class tables they write have all slots of Fable.exe.`
