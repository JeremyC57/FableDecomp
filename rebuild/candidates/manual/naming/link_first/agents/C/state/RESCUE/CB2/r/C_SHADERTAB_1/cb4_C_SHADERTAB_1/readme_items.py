SW='with switches of the shared headers'
SOURCE='orders 2 and 3 of the list of faulty class tables, group OTHER: the shader classes, the vertex and index buffers and the local detail primitives'
HEADERS='Ten shared headers get opt-in switches, off by default (add-only, no layout changes): engine/CVertexShader.h, engine/CPixelShader.h, engine/CVertexBufferBase.h, engine/CVertexShaderConstantLayoutEmpty.h, engine/CEngineParticleSimulationRenderData.h, engine/CFailedAllocationHandler.h, engine/CLandscapeBackgroundPatch.h, engine/CPatchTesselationEdgeStrip.h, engine/CLocalDetailPrimitiveRepeatedMesh.h and engine/CLocalDetailPrimitiveMeshZSpriteBatch.h. engine/CLocalDetailPrimitiveMesh.h is new; its comment names the PDB records.'
TITLE='shader classes, vertex buffers, landscape patch and local detail primitives write whole class tables, NROWS landed rows'
PROBLEM='These rows were landed with small local classes. Their class tables had one or two slots where Fable.exe has up to ten, or named functions that do not exist.'
DIRECTION='No old name is in a PDB; every new name is (raw search of Ego_r.pdb, Ego_d.pdb and FableWin.pdb). `??0CVertexBufferBase@@IAE@XZ` and `??0CShaderConstantRange@@QAE@JK@Z` stand in Ego_d.pdb and FableWin.pdb, because Ego_r.pdb expands them; all others stand in all three.'
SIGS=''
SUBJECT='shader classes, vertex buffers and local detail primitives write whole class tables, NROWS rows'
BODY='The constructors and destructors of the shader classes, the vertex and index buffers, the landscape patch and the local detail primitives stand on the shared headers, and the class tables they write have all slots of Fable.exe.'
OPEN='''Two of the tables stay faulty in rows outside this kit. 0x0129B874 (`CFailedAllocationHandler`): 0x009FC5C0 and 0x009FC700, which come with the resource list. 0x0129B860 (`CMovableResource`): 0x00A4EE10 comes with the 3D animations; 0x00BB6730, 0x00BBBBC0, 0x00BC5420, 0x00BDDE80 and 0x00BDDFB0 come with the primitive managers and the cloth renderer. The manager classes around the shaders in 0x00BA8C70, 0x00BB1900, 0x00BB99A0 and 0x00BC2280 are still local classes; they write no class table of their own.'''
ITEMS=['''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**Not plain renames.** These homes change their signature or their class, each by the PDB line and by the bytes:

| Home | Was | Now |
|---|---|---|
| 0x00A63020 | `CVertexShaderConstructorView`, stand-in types, public | `CVertexShader::CVertexShader(const CArray<unsigned long>&, const _D3DVERTEXELEMENT9*, const CCharString&, const CCharString&)`, private; its caller 0x00A5D510 is in the kit |
| 0x00A62FC0 | `CVertexShaderData(void*, void*, long, long, long)`, public | the PDB signature with the Direct3D pointers and two strings, private |
| 0x00BDAF80 | second parameter `long` | `unsigned long` |
| 0x00BDF6D0 | `RenderUpdate(int, int, int, int, int)`, not virtual | the virtual `RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float)`, slot 4 of the local detail tables |
| 0x00BDAEC0 | `CMulti_00bdaf60::Override_00bdaf60` | the deleting destructor of `CEngineLandscapeMemoryManager` through its second base, adjustor 4 |''',
'''**Homes of other slots.** 0x00A630D0 and 0x00A5ED00 are the deleting destructors of private destructors (`EAE`); 0x009E27E0 is a protected constructor (`IAE`); 0x0098DE90, 0x00BDAF60 and 0x00BDFD60 had made-up names. Callers inside the kit: 0x00A62FC0, 0x00A5EC40, 0x00BDAEC0 and 0x00BD9ED0. No row outside the kit binds an old name.''',
'''**Four rows come from kits that are not built yet** (C_SHADERNAMES_1 and C_ENGNAMES_3 of the same account, agreed there): 0x0098ABF0, 0x0098DE90, 0x009E1690 and 0x00BD9ED0, with the homes 0x00BDAF60 and 0x00BDAEC0.''',
'''**Deleting destructors of the local detail classes.** Fable.exe calls the class's own `operator delete` there. For `CLocalDetailPrimitiveMesh` it is `operator delete(void*, CMovableResource*)`, 0x00BF9920, called with an owner of 0: the class has two overloads in the PDBs, and the one with a single parameter calls the other. For the other two classes the call of `CEngineLandscapeMemoryManager::FreeVirtual`, 0x00BD9B90, is expanded.''',
'''**Abstract classes.** `CMovableResource` and `CFailedAllocationHandler` cannot be made on their own. 0x009D5110, 0x009D5140 and 0x00BDF720 therefore make an object of a small derived class in an anonymous namespace; with its class table VC7.1 writes the deleting destructor of the base. The class is marked "Scaffolding, not retail" in the file.''',
'''**One new test**: the constructor 0x00A62FB0 has the whole class now, so its object needs the other two functions of the table. The test supplies them and checks what the old one did (size, data pointer, returned object, table reached), and each of the three slots.''',
'''**0x00BB1DB0 `CParticleSimulationRenderData::CParticleSimulationRenderData()` becomes pick-any** (`HOME_CHANGE.tsv`): it is compiler-generated in Ego_r.pdb and FableWin.pdb, nothing in Fable.exe calls it, and the constructors of the derived class have it expanded. It is a thin row on the unit of 0x00BB63A0, whose object holds the copy. No landed object outside the kit holds one.''',
]
