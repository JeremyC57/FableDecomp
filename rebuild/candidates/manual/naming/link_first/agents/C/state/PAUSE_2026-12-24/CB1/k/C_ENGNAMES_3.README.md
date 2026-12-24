# C_ENGNAMES_3: 13 rows, five engine units get right class tables, and six deleting destructors come from them

Account C link-first kit, second follow-up of C_ENGNAMES_1 (plan C4). Every row's own function keeps its bytes. No header changes.

**Problem.** Six rows hold compiler-made functions (five deleting destructors and one adjustor thunk) under made-up names. As thin rows they compile the unit that stores their class table, so their object holds all class tables of that unit, and the gate compares each slot with Fable.exe (step 6). Each of the five units had a table that was wrong. So the units are cured first, and the thin rows follow in the same kit.

**Units cured.** One or two lines each, in the unit's own class model.

| Unit | What was wrong | Edit | Rows it frees |
|---|---|---|---|
| 0x00AAB810 CActiveSoundInfo | the table was one slot longer than in Fable.exe | the made-up virtual function `v00` is gone; the class has only the destructor of its base | 0x00AAC7D0 |
| 0x00AF7A90 NParticleEngine::CParticle | the table was one slot short, and the copy of the deleting destructor called another `operator delete` | slot 1 `Delete()` declared (landed row 0x00AF7AF0), and the class's `operator delete` (0x00AF8650) | 0x00AF7B40 |
| 0x00BD9ED0 CEngineLandscapeMemoryManager | slot 2 of the base CMovableResource was pure, Fable.exe has the function 0x009D50F0 there | CanRelocateData is no longer pure | 0x00BDAF60, 0x00BDAEC0 |
| 0x00BCA770 CEnginePrimitiveManagerSpriteTrails | CShaderBase had two slots, Fable.exe has three; CVertexShader had its own GetDebugName, where Fable.exe has the one of CShaderBase (0x00987CF0); its CountReferences was public | slot 2 CountReferences declared pure in CShaderBase; in CVertexShader it is private, as in both PDBs, and GetDebugName is gone (as FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE does in engine/CVertexShader.h) | 0x00BCBE80 |
| 0x00BCC5F0 CEnginePrimitiveManagerWeaponTrails | the same | the same | 0x00BCD7A0 |

**Names.**

| Row | Is | Evidence |
|---|---|---|
| 0x00AAC7D0 | `??_GCActiveSoundInfo@@UAEPAXI@Z` | no PDB; the type descriptor of the class table 0x0129E674, slot 0 |
| 0x00AF7B40 | `??_GCParticle@NParticleEngine@@UAEPAXI@Z` | Ego_r.pdb, FableWin.pdb (as `??_E`), Ego_d.pdb; slot 0 of 0x0129F4F0 |
| 0x00BCBE80 | `??_GCEnginePrimitiveManagerSpriteTrails@@UAEPAXI@Z` | Ego_r.pdb, FableWin.pdb; slot 0 of 0x012A6A10 |
| 0x00BCD7A0 | `??_GCEnginePrimitiveManagerWeaponTrails@@UAEPAXI@Z` | FableWin.pdb, Ego_d.pdb; slot 0 of 0x012A6AEC |
| 0x00BDAF60 | `??_GCEngineLandscapeMemoryManager@@UAEPAXI@Z` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb; slot 0 of 0x012A7CBC |
| 0x00BDAEC0 | `??_ECEngineLandscapeMemoryManager@@W3AEPAXI@Z` | no PDB lists thunks; the compiler's spelling; slot 0 of 0x012A7CA8, the table of the base at +4 |
| 0x00BCBEA0 | `~CEnginePrimitiveManagerSpriteTrails` | FableWin.pdb; called only by 0x00BCBE80 |
| 0x00BCD7C0 | `~CEnginePrimitiveManagerWeaponTrails` | FableWin.pdb; called only by 0x00BCD7A0 |

**Tables that leave (VT_GONE.tsv).** The old text of the thunk 0x00BDAEC0 made it with three invented classes. Each stands for a real class of Fable.exe, and the unit 0x00BD9ED0 emits the real table:
- CFirstBase is CFailedAllocationHandler: the first base, at offset 0 (class table 0x0129B874).
- CSecondBase is CMovableResource: the second base, at offset 4 (0x0129B860). The thunk subtracts exactly these 4 bytes.
- CMulti_00bdaf60 is CEngineLandscapeMemoryManager, the class with both bases. Its table for the first base is 0x012A7CBC, whose slot 0 is 0x00BDAF60; its table for the second is 0x012A7CA8, whose slot 0 is this thunk.
The type descriptors in Fable.exe name the class and give both offsets.

