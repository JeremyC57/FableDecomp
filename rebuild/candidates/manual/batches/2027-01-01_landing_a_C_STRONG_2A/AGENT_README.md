# C_STRONG_2A: the static mesh renderer as one unit, and three inline functions as inline

Eighteen rows, all proven by the builder. Fifteen are one file now: the row of `RenderMeshPrimitive` 0x00BA5260 holds the unit, and fourteen thin rows include it. The other three are small inline functions that the unit uses. Every function keeps its bytes and its call targets. No header changes, one catalog line changes. No new row, no name move, no asm, no volatile.

**Real faults of the head, cured here.** 0x00BA48F0 used short copies of `GetDiffuseTexture` (297 bytes, Fable.exe 613) and `GetBumpTexture` (288, Fable.exe 597), both strong, and a short pick-any copy of `CGraphicInfoFrame::GetTexture` (220, Fable.exe 417). It is a thin row now and uses the right ones. Its two getters also read `g_pEnginePrimitiveRenderer`, a second name for `NEngineInternal::GPPrimitiveRenderer` 0x01436E80.

**No more doubled functions in this file.** At the head 0x00BA5260 and 0x00BA6240 each carried their own copies of the functions they share, strong ones included.

## Why these functions are one file

| evidence | what it says |
|---|---|
| Fable.exe | the ten ordinary functions stand between 0x00B9CB10 and 0x00BA7820, the five inline ones behind them between 0x00BA7990 and 0x00BAA380; the next file starts at 0x00BAA410 |
| FableWin.pdb, object | all ten ordinary functions are in Engine_Primitive_Manager_Static_Meshes.obj |
| FableWin.pdb, lines | the ten are engine_primitive_manager_static_meshes.cpp 753-1860; the five are engine_primitive_manager_mesh_base_inline.hpp 44-72, 78-107, 113-134, 139-155, 310-332 |

So the five texture functions are `inline` in the unit (pick-any, on account A's MAY list) and `RenderMeshPrimitiveBlocks` 0x00BA1110 is a plain function.

## What needs reading

**0x00BA6240 joins the unit.** An earlier attempt failed on its local `FlushRender`. Some of its spellings had been fitted, not read. With the texts of the debug build all fifteen functions are equal. One line for each:

| function | FableWin.pdb | text now | before |
|---|---|---|---|
| `CRenderManagerCore::FlushRender` | 0x02CABE80, lib_render_manager_core_inline.hpp 139-175 | calls `SetStreamSource(0, 0, 0, 0)` itself, one result variable for both device calls | `SelectVertexBuffer(0, 0)` in 0x00BA6240 |
| `GetAppropriateLOD` | 0x02E78E30, engine_primitive_manager_mesh_base_inline.hpp 288-304 | four locals and a `for` loop that returns from inside | three locals, `while` with a joined condition |
| `C3DVector::GetSquaredMagnitude` | 0x01907260, lib_coord.hpp 428-430 | `(X*X)+(Y*Y)+(Z*Z)`, header switch that exists already | another order |
| `C3DVector::GetMagnitude` | 0x01B52910, lib_coord.hpp 416-418 | `GFRoot(X*X+Y*Y+Z*Z)`, header switch that exists already | a named sum in the order X, Z, Y |
| `C3DVector::Dot` | 0x01D89990, lib_coord.hpp 540-542 | `(X*x)+(Y*y)+(Z*z)`, header switch that exists already | the same without the brackets |

The functions that use them, 0x00BA6240 (2,937 bytes), 0x00BA5260 (4,056) and 0x00BA9CB0 (403), are equal to Fable.exe. The names of the locals in `GetAppropriateLOD` are descriptive.

**One layout for the renderer's shared data.** 0x00BA6240 and 0x00BA5260 read two different partial layouts of `CEnginePrimitiveRendererSharedData`. The unit takes the header's full one (`_RENDERSETTINGS`, `_SILHOUETTES`, `_SHADERS`); four switches that select nothing any more are gone.

**Three inline functions, 0x00B38890, 0x009D8AD0, 0x009D8B40.** `PeekSceneData` is engine_shadow_renderer2.hpp 86, the constructor and destructor of `CScopedShadersEnable` are lib_shader_render_manager_inline.hpp 293-296 and 302-305. The linked FableWin keeps one copy of each, and it comes from an object that only uses it (engine_lighting.obj, Engine_landscape.obj), as with inline functions. Their rows were strong and clashed with the copies that come with 0x00BA6240. Each row now takes the function from its shared header; a marked helper makes the compiler write it. 0x00B38890 loses two local classes. MAY lines by account A.

**Catalog line of 0x00BA9CB0.** CompilerFlags from `/O2 /Oy /W3 /d2inlT250` to the base flags: as a thin row it compiles the unit, and is equal without the switch.

**Comment heads.** Each thin row keeps its own. Changed in them: a wrong `Leaf:` line in 0x00BA1110 (now the full name), `g_pRenderManagerCore` (now `NEngineInternal::GPRenderManager`), and remarks that no longer hold in 0x00BA6240, 0x00B9E750, 0x00BA9CB0 and 0x009D8B40.

## Tests

- Fifteen rows have a new test that links the row's own object.
- Thirty wrong variants, two or more for each of the fifteen except 0x00B38890, which has one: all rejected (logs/variants.txt).
- 0x00BA5260, 0x00BA2350 and 0x00BA6240 keep their tests. Those are models that do not run the object (MODEL_TESTS.tsv). What speaks for these three is the comparison with Fable.exe.

## Results

- builder, at 3256e2a54f: 18 rows proven, 0 renames, 0 table lines, 0 lines left
- strict leaf and headers: 23 of 23 RELOCATION_MATCH with PASS: the 18 rows, five of them graded twice by the script; no SHARED_HEADER_AVAILABLE note
- tests: 18 of 18 PASS
- own functions: head object and kit object hold the same bytes for all 18 rows; the address fields differ only in the numbers of the local jump labels of 0x00BA2350
- 3d: orphan_check rc 0
- 6: 562 references, 0 bad; 6b: 0 clashes. Of the new names 151 outside copies were read: all 151 are pick-any and identical
- 7b: gained 0 by unit. Linked row by row it gains two names, `RenderPrimitiveToShadowBuffer` and `SetupStaticBlocksNoMorph`, because every thin row compiles the whole unit
- selection changes: 8 of 18 rows, strong to pick-any, all stated in HOME_CHANGE.tsv; home_change.py --report rc 0
- package gate PASS, pre-check PASS

Hand-written files: CATALOG_EDITS.tsv (one line), HOME_CHANGE.tsv (eight lines), MODEL_TESTS.tsv (three lines; added after the package gate and the pre-check). The builder ran with a local commit that held only the catalog line (28eda4bcf2); it is taken back and was never pushed. logs/edits.patch is left out (401 kB); the stage holds the same texts.

## Not checked

- No full link and no run of the game.
- No emulator run: no function of the kit changes its bytes.
- The model tests of the three rows above.

## Landing

- Queue subject: `land: the static mesh renderer is one file again, with the texture functions of Fable.exe`
- Body: `SetupStaticBlocksNoMorph used shortened copies of GetDiffuseTexture, GetBumpTexture and GetTexture. It now stands with the other fourteen functions of engine_primitive_manager_static_meshes.cpp in one unit and uses the real ones. Three small functions that the debug build keeps inline are inline here too. All 18 functions keep their bytes and call targets; fifteen rows have a test that runs their own object.`
