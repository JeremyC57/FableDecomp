# ESCALATE_00bf4570: CEngineLandscapePatch::RenderForeground (FIX9, not landable)

Closest form so far: **DIFFER(4896v4880)** at the true extent, with **15 masked hunks**. FIX8's best had 43. One real site is
left: the capture block at 0xBF45A0, plus the alignment pad it shifts. See ESCALATE.md.

## Contents
- **`rows/00bf4570.cpp`**: FIX8's row with four edits:
  - `ForegroundCanDraw` is read directly (FableWin).
  - The assert reads `TexturesLoaded && ForegroundNeeded` (FableWin).
  - **RN-FIX9-1 (fitted):** the `current_render_mode` initialiser moves before `SetAlphaBlendEnable(true)`.
  - **RN-FIX9-2 (fitted):** the five Get*VertexShader calls take `light_list->LightCount` (Ego_r.pdb member) instead of `GetCount()`.

  It keeps the RN-FIX8-1 guarded `__assume(0)` / `__builtin_unreachable()` default and FIX8's row-local FABLE_FORCEINLINE
  CalcShortestDistanceToPointSquared and FlushRender. It has no `__asm`, `naked`, `_emit`, `volatile` or bare `__forceinline`.
- **`orig/00bf4570.cpp`**: the landed head source.
- **`HEADERS/engine/`**: FIX8's three add-only opt-in headers.
  - CEngineLandscapeRenderer.h is **rebased** on the current worktree (f140c088f9). It keeps FAB2/FIX7's BACKGROUND_SHADERS block
    and adds FIX8's FOREGROUND_SHADERS block.
  - Against the worktree, every header only adds lines (+18 / +12 / +6).
- **`TABLE_CHANGES.tsv`**: FIX8's 11 adds, plus `?RenderForegroundWater@CEngineLandscapePatch@@QAEXXZ 00bf44a0`.
  - The 12 symbols are the row's relocation symbols that have no binding in reloc_bindings.tsv (checked by objdump -dr on the
    built object). None of the 12 is already present.
  - FIX8's BINDING_NAMES flags for 00bf44a0 and 00b46c80 came from the address column, not the target column:
    - Target 00b46c80 is already correctly bound to UpdateGlobalLightingStates.
    - Target 00bf44a0 had no binding, so it is added here.
- **`REBOUNDS.tsv`**: 4431 -> 4880 (carried over from FIX8).
- **`evidence/`**:
  - `GRADES.log`: g1..g3.
  - `HUNKS_g1.txt`: mnemonics only. Retail bytes are not copied into this run.

## Neighbour 0x00BE6F70 (includes the changed CEngineLandscapeRenderer.h)
- g2 with this run's HEADERS overlay: RELOCATION_MATCH.
- g3, the control with worktree headers: RELOCATION_MATCH.

Both are q.py non-strict harness runs. A vland strict-headers regrade was not run.

## Not done, because the row is not landable
No behaviour test, EXPECTED_MOVES, vland/strict gate, purity gate, pkland or witness run.
