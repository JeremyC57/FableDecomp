# LF2_WEATHERMASK_1 — CEngineWeatherRenderer::AddWeatherMask binds its row

Clears one group-2 wrong binding: 0x00B50C80 (`W_nonrow_copy_strong`).
The binder 0x00BB6B50 defined its own strong stand-in copy of
`?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z` and bound to it. The row at 0x00B50C80 was spelt `...J@Z` (long).

| Address | Change | Grade |
|---|---|---|
| 0x00B50C80 | self respelt `...@@J@Z` → `?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z` (Ego_r 0x009F21E0 + FableWin 0x02D39AF0); `long unused` → `unsigned long flags`, never read | MATCH |
| 0x00BB6B50 | leaf unchanged; the stand-in body is removed, along with its undefined helper `FindRef_CEngineWeatherRenderer_AddWeatherMask_0` | RELOCATION_MATCH |

The stand-in body was there for codegen. Without it, a named local `CWeatherMask mask(...)` schedules its stores apart from the loads (DIFFER(136v136)).
Passing the mask as a temporary built in the call matches retail's interleaving with no device: the call is
`g_pEngineWeatherRenderer->AddWeatherMask(CWeatherMask(...), primitive->Flags);`.
The object now references only the PDB spelling, and that spelling resolves to the row.

Both rows are also ported off their local models onto the shared headers, because the strict regrade rejects local models (HEADER_POLICY):
- 0x00B50C80 uses engine/CEngineWeatherRenderer.h, in the RENDERRAIN branch on 0x00B54890's define set, plus engine/CWeatherMask.h.
- 0x00BB6B50 uses C3DBoundingSphere / C3DBoundingBox / CMatrix3x4 / CWeatherMask / CEngineSubPrimitiveBase (`GetParentBase`) / CEngineWeatherRenderer.
  CEngineInternalPrimitiveWeatherMask has no engine header, so it stays a row-local class derived from the shared CEngineInternalPrimitiveBase.

Header opt-ins (guarded, add-only, no layout change):
- `CWeatherMask.h`: `FABLE_RETAIL_CWEATHERMASK_CTOR` adds the member-initialising constructor (Ego_r `??0CWeatherMask@@QAE@ABVC3DBoundingSphere@@ABVC3DBoundingBox@@ABVCMatrix3x4@@M@Z`).
  The size assert is pinned at AT(17).
- `CEngineWeatherRenderer.h`: `FABLE_RETAIL_CENGINEWEATHERRENDERER_ADDWEATHERMASK` declares `AddWeatherMask(const CWeatherMask&, unsigned long)`.

RESIDUAL_OK: the old J spelling appears only in the two host-model tests.
Tracker move (EXPECTED_MOVES.tsv): 0x00B50C80 split_fixable -> agree_pdb.
No new homes, no pilot slot. No retail bug.

Gated at 170150c66c: `KIT_LF2_WEATHERMASK_1_GATES_PASS` (`logs/land_check.log`). Step 5 pk_all NEQ 0; step 6b 2 row objects, 0 clashes; step 7b owner link 0 LNK2005; step 8 moves 1 expected 1.

## Landing
- Queue subject: `land: make RenderSubPrimitive call the AddWeatherMask row instead of its own stand-in copy`
- Body: `0x00B50C80 takes the PDB spelling ?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z (Ego_r + FableWin; was the long J form); 0x00BB6B50 drops its strong stand-in copy and passes the mask as a temporary, which keeps it RELOCATION_MATCH. Clears the 0x00B50C80 wrong binding.`
