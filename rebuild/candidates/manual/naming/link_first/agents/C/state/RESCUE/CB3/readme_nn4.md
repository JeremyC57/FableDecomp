# C_NONAME_4: 13 rows leave the empty destructor of a header class to the compiler

Account C kit (builder CB3), the last of the C_NONAME kits. 13 rows and 1 shared header; no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--headers`) at BASESHA, gated at GATEDSHA.

**7 rows set switches of shared headers:**

| Row | Function of the row | Switches that it sets now |
|---|---|---|
| 0x00AA5C80 | C3DMeshFileXLoader_C3DMeshFileXLoader | `FABLE_RETAIL_C3DMESHFILEXLOADER_IMPLICIT_DTOR` |
| 0x00B9A4A0 | CEnginePrimitiveManagerRepeatedStaticMeshes_RenderPrimitive | `FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS`, `FABLE_RETAIL_CENGINESUBPRIMITIVEBOUNDINGBOX_IMPLICIT_DTOR` |
| 0x00BADE40 | CEnginePrimitiveManagerSprites_RenderSprite | `FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS` |
| 0x00BB5040 | CEngineClothRenderer_CEngineClothRenderer | `FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR` |
| 0x00BC14E0 | CEnginePrimitiveManagerParticleSpriteGroup_CEnginePrimitiveManagerParticleSpriteGroup | `FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR`, `FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS` |
| 0x00BC6930 | CEnginePrimitiveManagerText_RenderPrimitive | `FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS` |
| 0x00BCA6B0 | CEnginePrimitiveManagerSpriteTrails_RenderPrimitive | `FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS`, `FABLE_RETAIL_CENGINESUBPRIMITIVESPRITETRAIL_IMPLICIT_DTOR` |

**6 thin rows have no edit of their own.** They include 0x00AA5C80, so their objects change with it: 0x00AA7030, 0x00AA7070, 0x00AA70B0, 0x00AA7120, 0x00AA7160, 0x00AA7460.

**One of the switches is new, off by default.** With the switch off, every including row compiles the text it had. It leaves out one bare declaration of a destructor.

| Header | New switch | Declaration that it leaves out | Used by |
|---|---|---|---|
| `engine/C3DMeshFileXLoader.h` | `FABLE_RETAIL_C3DMESHFILEXLOADER_IMPLICIT_DTOR` | `virtual ~C3DMeshFileXLoader();` | 0x00AA5C80 |

The other switches in the first table exist already and do the same for their classes.

JOINED

## 1. What changes, and why

**Problem.** The compiler puts a copy of a class's deleting destructor into every object that holds the class table. The headers of these classes declare a destructor `virtual ~X();` without a body. The copy therefore calls `~X`, and no such function exists: in Fable.exe the compiler wrote that destructor itself, it is empty, and the deleting destructor calls the base class's destructor directly. A link would look for the missing name.

**Change.** The switches take the declarations out for these rows. The compiler writes the destructor again, and the copy calls what the function in Fable.exe calls. The copy is equal to Fable.exe now, call targets included.

| Row | Function of the row | Copy in its object | It called until now (no such function) | It calls now, as Fable.exe does |
|---|---|---|---|---|
| 0x00AA5C80 | C3DMeshFileXLoader_C3DMeshFileXLoader | `??_GC3DMeshFileXLoader@@UAEPAXI@Z` | `??1C3DMeshFileXLoader@@UAE@XZ` | 0x00A9A900 `??1C3DMeshFileLoader@@UAE@XZ` |
| 0x00AA7030 | C3DMeshFileXTextureIndexChunk_scalardeletingdestructor | `??_GC3DMeshFileXLoader@@UAEPAXI@Z` | `??1C3DMeshFileXLoader@@UAE@XZ` | 0x00A9A900 `??1C3DMeshFileLoader@@UAE@XZ` |
| 0x00AA7070 | C3DMeshFileXMappingInfoChunk_scalardeletingdestructor | `??_GC3DMeshFileXLoader@@UAEPAXI@Z` | `??1C3DMeshFileXLoader@@UAE@XZ` | 0x00A9A900 `??1C3DMeshFileLoader@@UAE@XZ` |
| 0x00AA70B0 | C3DMeshFileXAnimatedPrimitiveChunk_scalardeletingdestructor | `??_GC3DMeshFileXLoader@@UAEPAXI@Z` | `??1C3DMeshFileXLoader@@UAE@XZ` | 0x00A9A900 `??1C3DMeshFileLoader@@UAE@XZ` |
| 0x00AA7120 | C3DMeshFileXBoundingSphereChunk_scalardeletingdestructor | `??_GC3DMeshFileXLoader@@UAEPAXI@Z` | `??1C3DMeshFileXLoader@@UAE@XZ` | 0x00A9A900 `??1C3DMeshFileLoader@@UAE@XZ` |
| 0x00AA7160 | C3DMeshFileXBoundingBoxChunk_ScalarDeletingDestructor | `??_GC3DMeshFileXLoader@@UAEPAXI@Z` | `??1C3DMeshFileXLoader@@UAE@XZ` | 0x00A9A900 `??1C3DMeshFileLoader@@UAE@XZ` |
| 0x00AA7460 | C3DMeshFileXAnimatedPrimitiveBlockChunk_scalardeletingdestructor | `??_GC3DMeshFileXLoader@@UAEPAXI@Z` | `??1C3DMeshFileXLoader@@UAE@XZ` | 0x00A9A900 `??1C3DMeshFileLoader@@UAE@XZ` |
| 0x00B9A4A0 | CEnginePrimitiveManagerRepeatedStaticMeshes_RenderPrimitive | `??_GCEngineSubPrimitiveBase@@UAEPAXI@Z` | `??1CEngineSubPrimitiveBase@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00B9A4A0 | CEnginePrimitiveManagerRepeatedStaticMeshes_RenderPrimitive | `??_GCEngineSubPrimitiveBoundingBox@@UAEPAXI@Z` | `??1CEngineSubPrimitiveBoundingBox@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00BADE40 | CEnginePrimitiveManagerSprites_RenderSprite | `??_GCEngineSubPrimitiveBase@@UAEPAXI@Z` | `??1CEngineSubPrimitiveBase@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00BADE40 | CEnginePrimitiveManagerSprites_RenderSprite | `??_GCEngineSubPrimitiveSprite@@UAEPAXI@Z` | `??1CEngineSubPrimitiveSprite@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00BB5040 | CEngineClothRenderer_CEngineClothRenderer | `??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z` | `??1CEnginePrimitiveRenderUtil@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00BC14E0 | CEnginePrimitiveManagerParticleSpriteGroup_CEnginePrimitiveManagerParticleSpriteGroup | `??1CEnginePrimitiveManagerParticleSpriteGroup@@UAE@XZ` | `??1CEnginePrimitiveManager@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00BC6930 | CEnginePrimitiveManagerText_RenderPrimitive | `??_GCEngineSubPrimitiveBase@@UAEPAXI@Z` | `??1CEngineSubPrimitiveBase@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00BC6930 | CEnginePrimitiveManagerText_RenderPrimitive | `??_GCEngineSubPrimitiveText@@UAEPAXI@Z` | `??1CEngineSubPrimitiveBase@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00BCA6B0 | CEnginePrimitiveManagerSpriteTrails_RenderPrimitive | `??_GCEngineSubPrimitiveBase@@UAEPAXI@Z` | `??1CEngineSubPrimitiveBase@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x00BCA6B0 | CEnginePrimitiveManagerSpriteTrails_RenderPrimitive | `??_GCEngineSubPrimitiveSpriteTrail@@UAEPAXI@Z` | `??1CEngineSubPrimitiveSpriteTrail@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` |

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** No name changes.

## 2. Evidence

- **Copies**: each copy named in the table equals the function of that name in Fable.exe after the change, in bytes and in call targets (section "Used copies" of the build's checks).
- **The rows' own functions** keep their bytes and their calls.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- The kit closes 18 lines of the list of names without a landed function, in 14 rows.

## 4. Not checked, and left out

- Rows of the same headers that do not hold such a copy were not changed.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 14 rows leave the empty destructor of a header class to the compiler (C_NONAME_4)`
- Body: `Shared headers declared destructors that have no function in Fable.exe, so the deleting destructors in the objects of these rows called names that nothing defines. Switches in the headers, off by default, take the declarations out for these rows. The copies call what Fable.exe calls now. No row's function changes a byte.`
