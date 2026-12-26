TITLE='engine primitives write whole class tables, NROWS rows'
SUBJECT='engine primitives write whole class tables, NROWS rows'
BODY='The constructors, factories and deleting destructors of the engine primitives and of the animation interpolators stand on the shared headers, and the class tables they write have all slots of Fable.exe.'
PROBLEM='These rows were landed with small local classes, or with a deleting destructor under a made-up name in slot 0.'
OPEN='No row of the kit stays open. Three callers outside the kit bind another name of a home (0x00BF9CC0, 0x00BFABA0, 0x00BFACC0); they are named above and follow in C_PRIMHOMES_1.'
TESTS='''Two tests change, because the local classes they built are gone; each checks the same as before.

- 0x00B32FF0: the old test had a local class with a nested function `Build`. The new one uses the shared headers and checks one call, on the manager at +0x298, that the description is handed on and that the handle's data is handed back.
- 0x00B98DE0: the old test had a local map and a local function of the sub mesh. The new one checks the same four values: mesh, map, index and flags.'''
ITEMS=['''**Callers outside the kit.** Three functions outside the kit call a home by a name that is neither the old nor the new name of the home, so the kit retires none of these names. The callers hold no class table and are cured in C_PRIMHOMES_1 (OPEN_CALLERS.tsv):

| Caller | Home | Name the caller binds |
|---|---|---|
| 0x00BF9CC0 | 0x00B31FE0 | `UpdateRepeatedStaticMesh` of a class `CLocalDetailRenderer` with a global `CAddMeshDesc` |
| 0x00BFABA0 | 0x00B32F70 | `AddRepeatedStaticMesh` of a class `CLocalDetailRenderer` with a global `CAddMeshDesc` |
| 0x00BFACC0 | 0x00B32FF0 | `AddRepeatedZSprite` of a class `CLocalDetailRenderer` with a global `CAddPrimitiveDesc` |

The call of 0x00BACDD0 at 0x00B46A1E stands in a function behind 0x00B46890 that has no row yet.''',
'''**Two rows without a class table.** 0x00B9AB30 writes a table of the kit and calls 0x00B991D0. At HEAD the home stands on a class `CEnginePrimitiveManagerRepeatedStaticMeshes_Methods`, and 0x00B9AB30 calls it by a third name, on a class `CEnginePrimitiveManagerRepeatedStaticMeshesMethods` with other parameter types. Both now have the name of both PDBs, `CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh`. The only other caller, 0x00B31FE0, was `Run` of a local class and is `CEnginePrimitiveRenderer::UpdateRepeatedStaticMesh`, so it comes along. Both rows stood in the plan of C_PRIMHOMES_1 and leave it.''',
'''**A home that becomes strong.** 0x00BACDD0 was landed as a function of an allocator template. It is `CEnginePrimitiveManager::AddPrimitive`, a plain function of its file (TO_STRONG.tsv has the proof).''',
'''**Homes that become pick-any.** The nine constructors 0x004C20D0, 0x004C2110, 0x004C2DD0, 0x004C2E20, 0x00BD92E0, 0x00BD94E0, 0x00BD9710, 0x00BD9830 and 0x00BD9940 are on the MAY list of home_change.py. Fable.exe expands the first four in 0x00BD92E0, in another object than their own, and the last five in the factories 0x00BD6DF0 and 0x00BD6B90.''',
'''**Outside copies.** 0x00B9C6F0 is a landed thin row on 0x00BA0FC0. The kit changes that file, so 0x00B9C6F0 is built again with it; its copy of `??_GCEngineInternalPrimitiveStaticMesh` is then the body of 0x00BA80F0. No used copy differs after the kit; at HEAD 24 did.''']
X="the constructor's body in the class; Fable.exe expands it in "
WHAT={'FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_IMPLICIT_DTOR':'the destructor is left to the compiler','FABLE_RETAIL_C3DANIMATIONINTERPOLATOR_CTOR_BODY':X+'0x00BD92E0','FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE':X+'0x00BD92E0 (one PDB, FableWin)','FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_DEFAULT_CTOR_INLINE':X+'0x00BD92E0 (one PDB, FableWin)',
'FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DCLOCKSPRITE_CTOR':X+'0x00BACFD0','FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DSPRITE_CTOR':X+'0x00BACFD0','FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SCENE_ADDPRIMITIVE':'`GetEnable` and `GetRenderLayerMask` with their bodies, expanded in 0x00B94D30, and the declaration of `AddToList` 0x00B8FDF0',
'FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP_CTOR':X+'0x00BC64F0','FABLE_RETAIL_CENGINEINTERNALPRIMITIVELIGHT_CTOR':X+'0x00B44EB0','FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_CTOR':X+'0x00BBCEB0. It needs the forced form: a plain inline one stays a call','FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH_CTOR':X+'0x00B9AB30 (one PDB, FableWin)',
'FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH':'the whole virtual list, with the slot addresses beside it','FABLE_RETAIL_CENGINEINTERNALPRIMITIVESHADOWEDSPOTLIGHT_CTOR':X+'0x00B44EB0','FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_TYPE_CTOR':'the protected constructor with type and flags for the flare sprite; expanded in 0x00BCDF50',
'FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_REPEATEDMESH_DECLS':'declarations of `AddRepeatedStaticMesh` and `UpdateRepeatedStaticMesh`','FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_ADDREPEATEDZSPRITE':'declarations of `AddRepeatedZSprite` and `UpdateRepeatedZSprite`','FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED':'declarations of the two homes 0x00B32F70 and 0x00B32FF0',
'FABLE_RETAIL_CENGINERENDERINFOANIMATEDMESH_CTOR':X+'0x00BD92E0 (one PDB, FableWin)','FABLE_RETAIL_CENGINESCENE_ADDPRIMITIVE':'the declaration of 0x00B94D30 with a reference, as in both PDBs','FABLE_RETAIL_CENGINESCENE_UPDATESTATS':'the member `UpdateStats` with its type (12 bytes, Ego_r.pdb); no layout change','FABLE_RETAIL_CENGINESCENEMAP_ADDPRIMITIVE_CALL':'the declaration of the private member 0x00B93B30, and `CEngineScene` as a friend',
'FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH_IMPLICIT_DTOR':'the destructor is left to the compiler'}
