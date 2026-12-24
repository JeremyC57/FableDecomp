# C_ENGNAMES_2: 3 rows, two virtual functions and a deleting destructor of the engine take the names of the PDBs

Account C link-first kit, follow-up of C_ENGNAMES_1 (plan C4). Names only: every row's own function keeps its bytes. No header changes.

**Problem.** Two landed rows stand in a slot of a class table of Fable.exe under a name that the class table does not use: without `virtual`, or with a made-up parameter type. So the units that store those tables disagree with them.

| Row | Was | Is | Evidence |
|---|---|---|---|
| 0x00B6CA10 | PeekSceneFilterFlags, not virtual, on a small class of its own | `?PeekSceneFilterFlags@CEngineLandscapeRenderer@@UBEKXZ` | FableWin.pdb (one PDB); slot 10 of the class table 0x012A2B54 |
| 0x00B6D6A0 | SetEffectQuality with the parameter `CEffectQualitySettings_00b6d6a0*` | `?SetEffectQuality@CEngineWaterRenderer@@UAE_NABVCEngineVideoOptionsDef@@@Z` | Ego_r.pdb, FableWin.pdb; slot 13 of the class table 0x012A3364 |
| 0x00B2EE00 | ScalarDeletingDestructor | `??_GCCompositeSurfaceCache@@UAEPAXI@Z` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb; slot 0 of the class table 0x012A116C |

**Fix.**
- 0x00B6CA10 uses engine/CEngineLandscapeRenderer.h, 0x00B6D6A0 uses engine/CEngineWaterRenderer.h and engine/CEngineVideoOptionsDef.h, with opt-ins that exist already. The local parameter class is gone. The field at +0x70 is EnableWaterReflection: Ego_r.pdb has it at +0x74, and all fields of that block stand 4 bytes earlier in Fable.exe.
- 0x00B2EE00 is an Option S thin row (OPTION_S.tsv): one include of the unit 0x00B2B910, where the compiler generates this function.

**Class table record.** VT_ACCEPT.tsv has one line, for 0x00B2EE00. Its object holds the class table of its unit, and slot 10 there is right (`?ReleaseTexture@CCompositeSurfaceCache@@UAEXXZ`), but the landed row 0x00B2B120 still has a stand-in name. C_RES_1 renames that row. The verdict is the one of the landed unit, word for word.

**Selection change (step 7d).** 0x00B2EE00 changes from a strong definition to a pick-any one: a deleting destructor, which the compiler always makes pick-any. No other row changes.

**Tests.** The tests of 0x00B6CA10 and 0x00B6D6A0 link the row and call the function on raw storage, because the classes have constructors that the test does not link. The test of 0x00B6D6A0 was a model before. The test of 0x00B2EE00 is a behaviour model that does not link the row; the bytes of a compiler-made function are shown by the leaf comparison.

