# C_COUNTEDPTR_1: the deleter of a counted pointer is only declared where the class is incomplete

Account C kit (builder CB2), from plan C6, group COUNTEDPTR_OPTIN. 38 rows, one existing opt-in line in each; no shared header, compiler flag or name changes. Built with `respell_batch.py prep / build` (identity lines in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 2baf76d759, gated at 67d546a1e4. It needs no other open kit.

## 1. What changes, and why

**Problem.** CCountedPointer<T>::DeleteData deletes a T. In almost all of these 38 rows T is only declared, so the row's own copy of the deleter calls no destructor. By plan C6 the behaviour differs from the landed row in 38 of the 41 copies that it lists for these rows. VC7.1 marks the copy as pick-any: a link may take it in place of the landed deleter, which does call the destructor.

**Edit.** `#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY` before the first include. The shared engine/CCountedPointer.h then declares DeleteData and does not define it. Three rows (0x00AF4EE0, 0x00AF6010, 0x00B8EC10) also take `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`, with which their copy of ReleaseData gets retail's body. Row 0x00A91640 has two deleters and one line for both. Five rows also get the full name in their `// Leaf:` comment: 0x00A42B80, 0x00A454F0, 0x00A455A0, 0x00AC3E00 and 0x00AF4EE0.

**Copies that leave: 43.** The row now only declares the function. The last column gives the differing copies of the function in all landed objects as `name_risk/COPIES.tsv` counts them (made before this kit).

| Landed row | Function | Rows of the kit | Bytes: copy at HEAD / landed row | Differing copies in COPIES.tsv |
|---|---|---|---|---|
| 0x00413300 | CCountedPointer<CCodeSectionManager>::DeleteData | 0x009BCF70 0x009BCFC0 0x009BD020 | 8 / 11 | 4; left: 0x00413590 |
| 0x00991E00 | CCountedPointer<CResourceBank>::DeleteData | 0x00991910 0x00A42B80 | 8 / 11 | 2; none left |
| 0x009A6BA0 | CCountedPointer<CDisplayManager>::DeleteData | 0x009A6FD0 | 8 / 11 | 1; none left |
| 0x009A6BD0 | CCountedPointer<CInputManager>::DeleteData | 0x009A7180 | 8 / 11 | 1; none left |
| 0x009A6BE0 | CCountedPointer<CGraphicBankManager>::DeleteData | 0x009A71F0 | 8 / 11 | 1; none left |
| 0x009A6BF0 | CCountedPointer<CMeshBankManager>::DeleteData | 0x009A7260 | 8 / 11 | 1; none left |
| 0x009A6C10 | CCountedPointer<CFontManager>::DeleteData | 0x009A7340 | 8 / 11 | 1; none left |
| 0x009A6C20 | CCountedPointer<CDriveManager>::DeleteData | 0x009A73D0 | 8 / 11 | 1; none left |
| 0x009A9030 | CCountedPointer<CDiskFileWin32>::DeleteData | 0x009A8840 0x009A9B60 0x009D1EE0 | 11 8 / 11 | 2; none left |
| 0x009A9040 | CCountedPointer<CThreadedFile>::DeleteData | 0x009A8840 0x009A9C80 0x009D56C0 0x009D5820 | 8 / 11 | 4; none left |
| 0x009A90B0 | CCountedPointer<NBankFileManager::CRetailBank>::DeleteData | 0x009A8840 0x009A9D10 | 11 8 / 11 | 1; none left |
| 0x009B0E90 | CCountedPointer<CSymbolMap>::DeleteData | 0x009B0470 | 8 / 11 | 2; left: 0x009E2E30 |
| 0x009C6640 | CCountedPointer<CFileInstaller::CFileInfo const>::DeleteData | 0x009C6A70 | 23 / 33 | 2; left: 0x009C47A0 |
| 0x009FFD20 | CCountedPointer<CTextureManager>::DeleteData | 0x00A002E0 | 8 / 11 | 1; none left |
| 0x00A018D0 | CCountedPointer<CCRCSymbolMap>::DeleteData | 0x00A01AA0 | 8 / 11 | 1; none left |
| 0x00A281B0 | CCountedPointer<C3DAnimationManager>::DeleteData | 0x00A29800 | 8 / 11 | 1; none left |
| 0x00A28510 | CCountedPointer<C3DQuadricBasedMeshOptimiser>::DeleteData | 0x00A29F50 | 8 / 11 | 1; none left |
| 0x00A28520 | CCountedPointer<C3DMeshStripifier>::DeleteData | 0x00A29FC0 | 8 / 11 | 1; none left |
| 0x00A47040 | CCountedPointer<C3DSkeletalMorphParameter::CShared>::DeleteData | 0x00A454F0 0x00A455A0 | 8 / 23 | 2; none left |
| 0x00A93A60 | CCountedPointer<C3DClothPrimitive>::DeleteData | 0x00A91640 | 23 / 11 | 0; none left |
| 0x00A982D0 | CCountedPointer<C3DGroup2>::DeleteData | 0x00A91640 | 52 / 34 | 0; none left |
| 0x00AB5DF0 | CCountedPointer<CSurface>::DeleteData | 0x00AB5E80 | 8 / 11 | 1; none left |
| 0x00AC3FD0 | CCountedPointer<CParticleProgram>::DeleteData | 0x00AC3E00 | 8 / 11 | 1; none left |
| 0x00AE91D0 | CCountedPointer<NParticleEngine::CParticleEmitter>::DeleteData | 0x00AE8C30 0x00AF1860 | 8 / 11 | 2; left: 0x00AE9450 |
| 0x00AECA50 | CCountedPointer<NParticleEngine::CParticleEmitterManager>::DeleteData | 0x00AEBE20 | 8 / 38 | 1; none left |
| 0x00AECBF0 | CCountedPointer<NParticleEngine::CPSCManager>::DeleteData | 0x00AEBE20 | 8 / 23 | 1; none left |
| 0x00AECCA0 | CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::DeleteData | 0x00AEBE20 | 8 / 23 | 1; none left |
| 0x00AF5CD0 | CCountedPointer<NParticleEngine::CPSCBase>::DeleteData | 0x00AF4EE0 0x00AF6010 | 8 / 11 | 3; left: 0x00AF4530 |
| 0x00B3E070 | CCountedPointer<CMovableResourceMemoryPool>::DeleteData | 0x00B3E4A0 | 8 / 11 | 1; none left |
| 0x00B825D0 | CCountedPointer<CParticleSimulation>::DeleteData | 0x00B82A50 | 8 / 11 | 1; none left |
| 0x00B8E690 | CCountedPointer<CVertexBufferWin32>::DeleteData | 0x00B8EC10 | 8 / 11 | 1; none left |

**Copies that become equal to the landed row: 3**.

| Landed row | Function | Rows of the kit | Bytes: copy at HEAD / landed row | Differing copies in COPIES.tsv |
|---|---|---|---|---|
| 0x00AF5E10 | CCountedPointer<NParticleEngine::CPSCBase>::ReleaseData | 0x00AF4EE0 0x00AF6010 | 53 / 53 | 5; left: 0x00AF4530 0x00AF6D90 0x00AF7570 |
| 0x00B8E770 | CCountedPointer<CVertexBufferWin32>::ReleaseData | 0x00B8EC10 | 53 / 53 | 4; left: 0x00B8DCD0 0x00B8EF60 0x00B8F950 |

**Plan entries.** Plan C6 (`agents/C/plans/C6/EDITS.tsv`): 44 entries closed, 41 CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY, 3 CCOUNTEDPOINTER_RELEASEDATA. Three entries of 0x00A91640 are not taken (vector<C3DVertex2>: 0x00A96A90, 0x00A96B30, 0x00A97040): they need explicit specialisations, a later group.

## 2. Evidence

Every row was compiled at HEAD and with the kit, and the two objects were compared section by section. The function of the row itself is byte-equal in all 38 rows (LEAFEQ.tsv); so is every other function that the tables here do not name.

**Copies that leave (rule R4b).** For 25 of them the census of retail calls binds the call of the row itself to the landed row. 18 are called one step further on: the row holds a copy of the caller, that copy is identical to its landed row, and the census of that landed row binds the call.

| Row | Function that leaves | Caller, landed at | Its census gives |
|---|---|---|---|
| 0x00991910 | CCountedPointer<CResourceBank>::DeleteData | 0x00992170 | 0x00991E00 |
| 0x009A8840 | CCountedPointer<CDiskFileWin32>::DeleteData | 0x009A9B60 | 0x009A9030 |
| 0x009A8840 | CCountedPointer<CThreadedFile>::DeleteData | 0x009A9C80 | 0x009A9040 |
| 0x009A8840 | CCountedPointer<NBankFileManager::CRetailBank>::DeleteData | 0x009A9D10 | 0x009A90B0 |
| 0x009B0470 | CCountedPointer<CSymbolMap>::DeleteData | 0x009B1F50 | 0x009B0E90 |
| 0x009BCF70 | CCountedPointer<CCodeSectionManager>::DeleteData | 0x00413590 | 0x00413300 |
| 0x009BCFC0 | CCountedPointer<CCodeSectionManager>::DeleteData | 0x00413590 | 0x00413300 |
| 0x009BD020 | CCountedPointer<CCodeSectionManager>::DeleteData | 0x00413590 | 0x00413300 |
| 0x009D56C0 | CCountedPointer<CThreadedFile>::DeleteData | 0x009A9C80 | 0x009A9040 |
| 0x009D5820 | CCountedPointer<CThreadedFile>::DeleteData | 0x009A9C80 | 0x009A9040 |
| 0x00A42B80 | CCountedPointer<CResourceBank>::DeleteData | 0x00992170 | 0x00991E00 |
| 0x00A454F0 | CCountedPointer<C3DSkeletalMorphParameter::CShared>::DeleteData | 0x00A47060 | 0x00A47040 |
| 0x00A455A0 | CCountedPointer<C3DSkeletalMorphParameter::CShared>::DeleteData | 0x00A47060 | 0x00A47040 |
| 0x00AC3E00 | CCountedPointer<CParticleProgram>::DeleteData | 0x00AC3FF0 | 0x00AC3FD0 |
| 0x00AEBE20 | CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::DeleteData | 0x00AECCC0 | 0x00AECCA0 |
| 0x00AEBE20 | CCountedPointer<NParticleEngine::CParticleEmitterManager>::DeleteData | 0x00AECAC0 | 0x00AECA50 |
| 0x00AEBE20 | CCountedPointer<NParticleEngine::CPSCManager>::DeleteData | 0x00AECC30 | 0x00AECBF0 |
| 0x00AF4EE0 | CCountedPointer<NParticleEngine::CPSCBase>::DeleteData | 0x00AF6010 | 0x00AF5CD0 |

**Helpers that leave with them.** Pick-any inline functions without a landed row, which only the copies above used (nothing in the new objects names them): 0x009C6A70: CFileInstaller::CFileInfo::`scalar deleting dtor'; 0x00A91640: C3DClothPrimitive::`scalar deleting dtor', C3DGroup2::`scalar deleting dtor', C3DGroup2::~C3DGroup2, CArray<C3DVertexBlend2>::~CArray<C3DVertexBlend2>, std::_Destroy<C3DVertexBlend2 *>, std::_STLP_alloc_proxy<C3DVertexBlend2 *, C3DVertexBlend2>::~_STLP_alloc_proxy<C3DVertexBlend2 *, C3DVertexBlend2>, std::_Vector_base<C3DVertexBlend2>::~_Vector_base<C3DVertexBlend2>, std::__destroy<C3DVertexBlend2 *, C3DVertexBlend2>, std::allocator<C3DVertexBlend2>::deallocate, std::allocator<C3DVertexBlend2>::~allocator<C3DVertexBlend2>, std::vector<C3DVertexBlend2>::~vector<C3DVertexBlend2>.

**Copies that become equal.** Each was compared with the landed row's own object: same bytes, same relocations, same names behind them.

## 3. Checks

- Build: 38 rows proven, 38 unchanged leaves, 0 lines left. Behaviour tests of the rows: 38 PASS (`logs/kit_tests.log`).
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed; no residual binder, no move, strict headers and strict leaves refuse no row.
- The kit renames nothing, so it leaves no orphan spelling. The three table lines add the rows' own proven spellings, which the table did not have.
- Full gate: `logs/land_check.log`.

**Not checked.** The rows 0x00B52250, 0x00B86C00 and 0x00B8D780 of the same group are not in this kit; they come with C_COMP_2. 0x00A69DA0 and 0x00B8DCD0 stay open: their own bytes change with the line. 0x00AC3E00 keeps its landed name with a pointer parameter (PBV); both PDBs have a reference (ABV). A later kit corrects it with its caller 0x00A91640.

## Landing

- Queue subject: land: 38 callers leave the deleter of a counted pointer to its landed row
- Body: 38 rows compiled CCountedPointer<T>::DeleteData themselves, most of them with T only declared, so that their copy of the deleter called no destructor, and a link could take such a copy. The rows now take the existing opt-in of engine/CCountedPointer.h that only declares it. No function of a row, no name and no header changes.
