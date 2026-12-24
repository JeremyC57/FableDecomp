# C_RES_1: class tables of the resources and of the landscape and mesh data that moves in memory

Account C kit (builder CB2), from plan C5, group RES: 68 rows, 8 shared headers, 31 names. Two more rows, 0x00A98430 and 0x00BDD640, include the file of a kit row (0x00A90790, 0x00BDD2F0) and follow it without a change of their own. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 3937361d27. It builds on C_SETNONCACHED_1 (`CGraphicFrame::Sizeof` in engine/CGraphicFrame.h), which has landed.

## 1. What changes, and why

**Problem.** These classes derive from CResource or CMovableResource. The rows' classes had one or a few made-up virtual functions, so the function tables that the constructors and destructors store were too short or named functions that do not exist. In a link such a table is taken as readily as a right one.

**Edit.** Every class has all its virtual functions now, in the order of retail's table and with the signatures and access of both PDBs. The tables in the kit's objects had 61 wrong slots before (`vtgate2.py` on the objects of 3937361d27). Three are left, all of one kind: slot 0 of CEngineLandscapePatch's table in the unit 0x00BF3A10 and its two thin rows, see 0x00BDD3E0 below.

Three ways were used:

- The row takes the class from the shared header. Eight headers have additions, off by default: engine/CLocalDetailCacheMap.h, engine/C3DMeshStats.h, engine/CContainmentVolume.h, engine/CManagedTextureOwner.h, engine/CLandscapeBackgroundSubNodeBase.h, engine/CLandscapeBackgroundSubNodeSplitBranch.h, engine/CCompositeSurfaceCache.h and the new engine/NParticleEngine_CParticleEmitterInfo.h.
- 0x00BDDDE0 takes CLocalDetailCacheMap::CObjectTypeCollection from engine/CLocalDetailCacheMap.h, where the class body is new (FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION). Members, order and access are those of both PDBs; SourceObjects is left out, because retail keeps RenderUpdateNeeded at +0x14 and the object is 0x18 bytes. The table 0x012A7D9C was read from Fable.exe: 0x00BDF9B0, 0x00BDDDE0, 0x00BDD910 and, inherited, CMovableResource::Verify 0x009D5100. Eleven other rows still have a class of that name of their own and can take this one later (`LEFT.tsv`). Two of them, 0x00BDDDA0 (the destructor) and 0x00BDF9B0 (its deleting form), are in this kit and keep their own class: both need the inline operator delete that calls FreeVirtual, which the shared class does not have yet, and 0x00BDDDA0 describes the second nested class of the same outer class as well.
- The row described the class itself already and has members that the shared header cannot express yet. Then the class is completed in the row. No row gets a class model that it did not have.

**The new header** engine/NParticleEngine_CParticleEmitterInfo.h holds CParticleEmitterInfo::CEmitterData, 40 bytes, with the members and virtual functions of Ego_r and FableWin. No header had the class. The three rows of CEmitterData use it.

**Names.** 31 functions get their PDB names. All stand in Ego_r and in FableWin, with these notes:

- 0x00AF19A0, the constructor of CParticleEmitterInfo::CEmitterData, 0x00BF8CC0 (CLandscapeBackgroundSubNodeSplitBranch::IsPatch) and 0x00BF8CD0 stand with the exact symbol in FableWin only. For the last two Ego_r has the function's name with another symbol, because its linker folded functions with equal bytes.
- The scalar deleting destructors of C3DAnimationInfo::CAnimationData (0x00A2DB10), C3DMeshStats (0x00A353F0) and CContainmentVolume (0x00A758E0) are listed in Ego_r and FableWin under the alias `??_E`. Ego_d has them as `??_G`, the scalar form, which is what the code is.

- 0x00AF19A0 had a parameter `unsigned long size`. FableWin has `CParticleEmitterInfo&`: the constructor stores its owner.
- 0x00ABF0C0 was the deleting destructor of a made-up class CNamedPointee_00abf0c0. LABELS.tsv and MANIFEST_RELABEL.tsv correct the label.

**Units and rows that only include another row.** The rows on the left have no code of their own.

| Rows | Unit | Why there |
|---|---|---|
| 0x00AE0600, 0x00AE0630, 0x00AE6070: constructor, destructor and deleting destructor of CParticleSimulation. 0x00AE3550, 0x00AE8520: constructor and deleting destructor of CParticleProgram | 0x00AE3670, ~CParticleProgram | both PDBs have the two classes in lib_particle_simulation.obj; retail has the constructor of CParticleSimulation expanded in 0x00AE3550 and its destructor in 0x00AE3670 and 0x00AE6070 |
| 0x00BF3A40, 0x00BF5D30: destructor and deleting destructor of CEngineLandscapePatch | 0x00BF3A10, its constructor | retail has the destructor expanded in 0x00BF5D30 |
| 0x00B2B120: CCompositeSurfaceCache::ReleaseTexture | 0x00B2AFD0, UpdateResourceSize | retail has UpdateResourceSize expanded in it, and calls it nowhere else in this file |
| 0x00ABEF60, 0x00ABF0C0: constructor and deleting destructor of CFilenames | 0x00ABF100, C3DMeshMaterial::LoadBinary | LoadBinary creates the object |
| 0x009CB330, 0x00A010A0, 0x00A2DB10, 0x00A353F0, 0x00A758E0, 0x00A8D700, 0x00AF1BD0, 0x00BF8D10: deleting destructors | the class's destructor or constructor: 0x009C8250, 0x009FE6C0, 0x00A26860, 0x00A2F190, 0x00A752F0, 0x00A89190, 0x00AF19A0, 0x00BF8C80 | the compiler writes the function next to the table |

In the first three units the expanded function is an ordinary function of the unit; the compiler expands it without a flag or keyword. Two forced inlines of 0x00BF5D30 are removed that way: on ~CEngineLandscapePatch and on the destructor of its counted pointer. The plan's form of 0x00AE0600 and of 0x00BF3A10 needed one more each, on the class's destructor; the units need none.

0x00AE3550 had a class text of its own, in which the constructor 0x00AE0600 was inline, so its object defined that function a second time; the builder's own run of step 6b found it. In the unit it has the shared CArray, CVectorMap and vector, and the CVectorMap constructor that clears Dirty (FABLE_RETAIL_CVECTORMAP_CTOR, an existing switch); the bytes are the same. 0x00BDD3E0 now declares the constructor 0x00BF3A10; without that line the compiler made one of its own (9 bytes, retail 48). Step 6b found this one too.

Each deleting destructor stands in slot 0 of its class's table and nowhere else in Fable.exe. The calls and table stores of every thin row were compared with Fable.exe.

0x00A8D700 differs from the plan. The plan's text, with a class of its own, gave a copy of C3DMeshStats's constructor that differs from retail. As a thin row of 0x00A89190 it has no such copy.

**Two homes turn pick-any** (HOME_CHANGE.tsv; both on the list of `home_change.py`):

- 0x0041BDB0, ~CGraphicFrameData: retail has it inline in 0x009FE6C0, and the kit's rows hold copies. The row uses engine/CGraphicFrame.h now; a small function in an unnamed namespace makes the object hold it, and a comment says that it is not retail's.
- 0x00ABEF60, the constructor of CFilenames, is made by the compiler (compgen=1 in Ego_r and FableWin).

**COMDAT selection.** The deleting destructors turn pick-any, as every one that the compiler makes itself: 0x009CB330, 0x00A010A0, 0x00A2DB10, 0x00A353F0, 0x00A758E0, 0x00AE8520 and 0x00AF1BD0.

**0x00BDD3E0** is the vector deleting destructor of CEngineLandscapePatch, in slot 0 of the table 0x012A8200. The object of 0x00BF3A10 holds the scalar one, 0x00BF5D30, which is right for that name; which of the two a link takes for the slot depends on the unit with the array delete. The slot in the object names ??_ECEngineLandscapePatch@@UAEPAXI@Z, which is retail's own name of 0x00BDD3E0; only the default that the compiler gives that name is the scalar form. VT_ACCEPT.tsv has the lines.

**Casts.** 0x00BF6D10 calls OnPostRelocation on its two branches. engine/CLandscapeBackgroundSubNodeSplitBranch.h keeps the branches as bytes, because a complete CLandscapeBackgroundTreeNode is not in a header yet, so the row has two `reinterpret_cast`. They add no code.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 68, and in the two rows that follow, 0x00A98430 and 0x00BDD640.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. None differs.

- The text that the compiler sees was compared for the 553 rows that include one of the first six changed headers and for the 27 rows that include engine/CLocalDetailCacheMap.h: no row outside the kit changes.

**Copies that differ from retail.** None in the kit's 68 objects (`pk_all.py`, every copy of a function that has a landed row).

**Outside copies.** The copies of the two pick-any homes in all landed objects are identical to them (`logs/HOME_COPIES.txt`: 308 rows compiled at 605d3a0ba5, 62 copies; the build's own step 6b read them again at 3937361d27: 62 copies of 0x0041BDB0, all identical). Of the other functions that the kit names, 11 copies in outside objects are identical, and one is not:

| Function | Home | Copy in | Bytes | Used | What differs | Cured by |
|---|---|---|---|---|---|---|
| ??_GCLandscapeBackgroundTreeNode@@UAEPAXI@Z | 0x00BF8CE0 (30 bytes) | 0x00BF6E20, the constructor of the class | 30 | yes, by the class table | the copy frees with the global operator delete; retail calls CEngineLandscapeMemoryManager::FreeVirtual | 0x00BF6E20 itself: its own class lacks the operator delete |

The copy is the same at HEAD, its home was pick-any there already, and this kit does not touch the row. It behaves differently from retail, so it is open work: 0x00BF6E20 is to take the class of the shared header with that operator delete.

## 3. Checks

- Build: 68 rows proven, 0 lines left. Behaviour tests: 68 PASS (`logs/kit_tests.log`). Two test files change, for 0x00BDC130 and 0x00BF3840: both functions are private in the PDBs, so the tests reach them through a small model of their own. What they check is the same.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`), call targets and row data against Fable.exe: passed.
- Full gate: `logs/land_check.log`.

**0x01436EA8.** 0x00BDE860 read this global under a made-up name (g_pEngineGlobals_01436ea8). It reads NEngineInternal::GPLandscapeRenderer now, from engine/CEngineLandscapeRenderer.h. The witness: all three PDBs have ?GPLandscapeRenderer@NEngineInternal@@3PAVCEngineLandscapeRenderer@@A, the global data records of Ego_r and FableWin place it directly behind GPEngine, GPCamera and GPLightingManager, and these stand at 0x01436EA4, 0x01436EA0 and 0x01436E9C; `reloc_bindings.tsv` has the binding with the landed row 0x00BEAE50. The other spellings that the table still has for this address are made-up names in other rows and stay.

**Open.** 0x00BDE860 calls CEngineLandscapeMemoryManager::AllocVirtual (0x00BD9AF0) by its PDB name now, with the parameters (long, CMovableResource*). The row 0x00BD9AF0 itself still has (long, long); it is not in this kit. Before, the call used a made-up class, so it found no home either.

**Thin row of a changed unit.** 0x009FFB80, one of the 68 rows, includes the file of 0x00B2D9F0 and gets the switch for engine/CManagedTextureOwner.h through that file. It has no change of its own.

**Open: four own names.** 0x009C8250, 0x00A24430, 0x00ABF100 and 0x00BDD2F0 are landed under names that differ from both PDBs in a parameter or an access letter. It is the same at HEAD, and this kit does not change them. A later kit, C_RES_2, gives them the PDB names together with 0x00BD9AF0.

**Changed `// Leaf:` comments.** They follow the names of the kit. Another spelling: 0x009FD7F0, 0x009FD830, 0x00A2F190, 0x00A5C6E0, 0x00A755A0, 0x00ABF0C0, 0x00AE3550, 0x00BDC140, 0x00BDDDE0, 0x00BF73A0, 0x00BF8D10. A new line: 0x009C7E00, 0x009CB330, 0x00A010A0, 0x00A23FC0, 0x00A25470, 0x00A2DB10, 0x00A353F0, 0x00A752F0, 0x00A758E0, 0x00ABEF60, 0x00AE8520, 0x00AF1440, 0x00AF19A0, 0x00AF1BD0, 0x00B2AFD0, 0x00B2B120, 0x00BDC130, 0x00BF3840, 0x00BF3A40, 0x00BF6B40, 0x00BF6D10, 0x00BF8CC0, 0x00BF8CD0. No `// Flags:` line changes.

## Landing

- Queue subject: land: resources and movable data store retail's class tables
- Body: 68 rows. The classes that derive from CResource and CMovableResource (text entries, animation and mesh data, particle programs, landscape maps and patches) declare every virtual function of the PDBs, so the tables in the objects name retail's functions. 31 functions get their PDB names. CParticleSimulation and CEngineLandscapePatch are one unit each, without a forced inline. Additions to seven shared headers are off by default; one header is new.
