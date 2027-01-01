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
