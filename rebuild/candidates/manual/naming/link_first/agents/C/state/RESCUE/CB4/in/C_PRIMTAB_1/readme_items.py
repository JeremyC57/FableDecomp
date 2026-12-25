SW='with switches of the shared headers'
SOURCE='order 2 of the list of faulty class tables, group OTHER: the primitive managers, the engine components and the local detail cache map'
HEADERS='Four shared headers get opt-in switches, off by default (add-only, no layout changes): engine/CEnginePrimitiveManagerDecal.h, engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h, engine/CEnginePrimitiveManagerRepeatedZSprites.h and engine/CLocalDetailCacheMap.h. The last one declares three functions (`Update` of the map and of the tree element, `StaticUpdate` of the collection group). Each of the other three switches gives the members, or the rest of the virtual list, with the types and names of Ego_r.pdb.'
TITLE='primitive managers, engine components and the local detail cache map write whole class tables, NROWS landed rows'
PROBLEM='These rows were landed with small local classes. Their class tables had fewer slots than Fable.exe has, or slots that named functions of other classes, and some callees had a made-up name.'
DIRECTION='No old name is in a PDB; every new name is (raw search of Ego_r.pdb, Ego_d.pdb and FableWin.pdb).'
SIGS='There are none.'
SUBJECT='primitive managers, engine components and local detail cache map write whole class tables, NROWS rows'
BODY='The constructors and destructors of the primitive managers, the engine components and the nested classes of the local detail cache map stand on the shared headers, and the class tables they write have all slots of Fable.exe.'
OPEN='''The manager classes around 0x00BB5040 and 0x00BB6710 (particle context, cloth renderer) come with a later kit. So do the other classes derived from `CEngineComponent`.'''
ITEMS=['''**Two rows that write no class table.** 0x00BDEBF0 (`CQuadTreeElement::Update`) and its caller 0x00BDED90 (`CLocalDetailCacheMap::Update`) called the tree element without its outer class. The first bound the old name of 0x00BDE020, which this kit retires, so both stand on engine/CLocalDetailCacheMap.h now. 0x00BDEBF0 takes its whole name `?Update@CQuadTreeElement@CLocalDetailCacheMap@@...` (both PDBs); it has two callers, itself and 0x00BDED90.''',
'''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**Not plain renames.** These homes change their signature or their class, each by the PDB line and by the bytes:

| Home | Was | Now |
|---|---|---|
| 0x00B59730 | `CEngineComponent::~CEngineComponent()`, not virtual | the same, virtual (slot 0 of table 0x012A2544 deletes through it) |
| 0x00B28CF0 | `CEngineStateBlocks::ScalarDeletingDestructor(unsigned int)` | the deleting destructor of `CEngineStateBlocks`, slot 0 of table 0x012A0ECC |
| 0x00B8CFD0 | `CEngineEnvironment::ScalarDeletingDestructor(unsigned int)` | the deleting destructor of `CEngineEnvironment` |
| 0x00B99D90 | parameter `CEngineSceneArray*` | parameter `CArray<CEngineScene*>&` |
| 0x00BDDA50, 0x00BDDD10, 0x00BDE020, 0x00BDFA10 | the class `CQuadTreeElement` without its outer class, or the deleting destructor as a plain function | the nested class `CLocalDetailCacheMap::CQuadTreeElement`; Ego_r.pdb and FableWin.pdb have it, for example `??0CQuadTreeElement@CLocalDetailCacheMap@@QAE@PAV1@JJJJ@Z`; `CanRelocateData` is virtual, table 0x012A7DF0 |
| 0x00BDF9E0 | no name of its own | the deleting destructor of `CLocalDetailCacheMap::CObjectCacheGroupCollection` |''',
'''**Callers.** Every call of a renamed home was looked up in Fable.exe and in the landed objects. 0x00B59730 has 30 call sites in 29 landed rows. 27 rows bind the virtual name already; 0x00B8CFD0 and 0x00B28CF0 are in the kit. They called it `CEngineEnvironment::Dtor` and `CEngineStateBlocks::Dtor`; retail has no such functions, the implicit destructors of both classes are folded into their deleting destructors. 0x00BDE020 `UnloadStaticContents` calls 0x00BDDA50 and had the class without its outer class too; it joins the kit with its new name and with its caller 0x00BDE160.''',
'''**Copies of the new names in other rows, cured in the kit.** 0x00BDDF30 (constructor of `CQuadTreeElement`) and 0x00BDE390 `LoadStaticContents` wrote deleting destructors of `CQuadTreeElement` and `CObjectCacheGroupCollection` that called the global `operator delete`; both nested classes have their own (`??3...@CLocalDetailCacheMap@@SIXPAX@Z` in FableWin.pdb), and Fable.exe expands it in 0x00BDFA10 and 0x00BDF9E0. The two rows have it now, and the copies equal their homes. 0x00BDDB90 `ClearCache` and 0x00BDDC00 `Clear` held an equal copy of 0x00BDDA50 `RemoveObjectCollections`, written as inline. The three functions stand in one file now, in the order of Fable.exe (both PDBs have them in Engine_Local_Detail_Cache.obj): 0x00BDDA50 is defined once, strong as at HEAD, VC7.1 expands it in the two later functions by itself, and these two are thin rows. 0x00BDDFB0 and 0x00BDE020 call it by its declaration, as Fable.exe does.''',
'''**Constructor and destructor in one file.** Retail calls 0x00B59730 out of line, and its own deleting destructor 0x00B59780 expands it. So the file of 0x00B59730 holds the constructor too, and 0x00B59710 and 0x00B59780 are rows of the same unit.''',
'''**Two tests changed.** 0x00BDE390: the row defines the nested class's own `operator delete` now, so the stand-ins the old test had for it are gone; the test counts `FreeVirtual` in place of them and has one check more. 0x00B28CF0: the old test only printed its line. The new one links the row with the constructor and checks the size, the ten state blocks through their own tables, slot 10, and that slot 0 runs the destructor of the base once and returns the object.''',
'''**Line to take out** of rebuild/oracles/reloc_bindings.tsv at the landing (tab-separated; a kit can only add lines): `??1CEngineComponent@@UAE@XZ	00b59730	00b33520`. It was needed while the home had the other name. The 26 other landed rows that bind the virtual name do without one.''',
]
