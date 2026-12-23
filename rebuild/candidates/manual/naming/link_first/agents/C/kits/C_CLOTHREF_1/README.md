# C_CLOTHREF_1: the constructor of C3DClothPrimitive takes a reference, as in the PDBs

Account C kit (builder CB2): 2 rows, 1 shared header, 1 name. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 88748bb3f5. It needs no other open kit.

## 1. What changes, and why

**Problem.** Our row 0x00AC3E00 takes the mesh file chunk as a pointer: ??0C3DClothPrimitive@@QAE@PBVC3DMeshFileClothChunk@@@Z. Ego_r and FableWin both have a reference: ??0C3DClothPrimitive@@QAE@ABVC3DMeshFileClothChunk@@@Z (lib_3d_cloth_primitive.obj). A pointer and a reference give the same machine code, so no byte comparison could show this.

**Edit.**
- 0x00AC3E00: the parameter is `const C3DMeshFileClothChunk& chunk`, and the body reads `chunk.` instead of `chunk->`. The name and the `// Leaf:` line follow.
- 0x00AC3E00's class declares the virtual destructor 0x00AC3B80, which is written in both PDBs (compgen=0). Before, the compiler made one of its own, and slot 0 of the class's table pointed at a deleting destructor of 40 bytes where retail's 0x00A96000 has 30. The table is right now (`vtgate2.py`). The wrong slot stood at HEAD already.
- engine/C3DClothPrimitive.h: the declaration behind FABLE_RETAIL_C3DCLOTHPRIMITIVE_CTOR has the reference. Only 0x00A91640 uses this switch.
- 0x00A91640, C3DPrimitive2::InitialiseFromMeshFileData, is the only caller in Fable.exe (0x00A92275). It passes `*cloth.Get()`.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in both.
- The object of 0x00A91640 differs in one place only: the name of the constructor at +0xC36.

**Copies that differ from retail and stay.** All seven are in the object of 0x00A91640, pick-any, and the same as at HEAD:

| Function | Landed row | Bytes in the copy | Bytes in retail | Used in the object |
|---|---|---|---|---|
| `?erase@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@QAEPAVC3DVertex2@@PAV3@0@Z` | 0x00A96A90 | 81 | 79 | yes |
| `?_M_insert_overflow@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@IAEXPAVC3DVertex2@@ABV3@ABU__false_type@2@I_N@Z` | 0x00A96B30 | 261 | 233 | yes |
| `?_M_insert_overflow@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEXPAVC3DVector@@ABV3@ABU__false_type@2@I_N@Z` | 0x0066E370 | 318 | 270 | yes |
| `?_M_fill_insert@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@QAEXPAVC3DVertex2@@IABV3@@Z` | 0x00A97040 | 311 | 307 | yes |
| `?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VC3DGroup2@@@@ABV3@ABU__false_type@2@I_N@Z` | 0x00A97CE0 | 318 | 218 | no |
| `?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DClothPrimitive@@@@V?$allocator@V?$CCountedPointer@VC3DClothPrimitive@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VC3DClothPrimitive@@@@ABV3@ABU__false_type@2@I_N@Z` | 0x00A97AB0 | 318 | 218 | no |
| `?resize@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXIABVC3DVector@@@Z` | 0x0075C040 | 98 | 87 | yes |

This kit changes none of them: the object differs from HEAD's in one name only. They are open work of the row 0x00A91640; whether they behave as retail was not decided.

**Open in the shared header.** engine/C3DClothPrimitive.h with FABLE_RETAIL_C3DCLOTHPRIMITIVE_CTOR still declares the destructor without `virtual`, while both PDBs have ??1C3DClothPrimitive@@UAE@XZ. Nothing in 0x00A91640 uses it. It is to be cured in one kit with the seven copies.

**Outside copies.** No other landed object defines a function that this kit names.

**COMDAT selection.** Unchanged for both rows.

## 3. Checks

- Build: 2 rows proven, 0 lines left. Behaviour tests: 2 PASS (`logs/kit_tests.log`). No test file changes. The test of 0x00AC3E00 has a model of its own that still takes a pointer.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.
- Not changed: 0x00AC3E00 keeps its own models of CArray, CParticleProgram, C3DGroup2, C3DMeshFileClothChunk and C3DClothPrimitive.

## Landing

- Queue subject: land: C3DClothPrimitive's constructor takes a reference, as in the PDBs
- Body: 0x00AC3E00 is ??0C3DClothPrimitive@@QAE@ABVC3DMeshFileClothChunk@@@Z in Ego_r and FableWin; our row had a pointer. Row, shared header and the only caller, 0x00A91640, change together. No byte changes.
