# Header overlay for row 0x00B22F30 (b1208 run 20, B12B)
Copy of the current rebuild/include/engine/NParticleEngine_ParticleInterpolation.h with one add-only section (0 lines removed).

| Header | Opt-in macro | What it adds | Evidence |
|---|---|---|---|
| engine/NParticleEngine_ParticleInterpolation.h | `FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATE_ULONG` | `#include "engine/GFFloatToLongNear.h"` and `namespace NParticleEngine { inline unsigned long FABLE_FASTCALL GFInterpolate(unsigned long from, unsigned long to, float interpolate) { return GFFloatToLongNear(from * (1.0f - interpolate) + to * interpolate); } }`, outside the PASS30 block. | FableWin.pdb ?GFInterpolate@NParticleEngine@@YIKKKM@Z (called at FableWin 0x02F60CC3 by GFInterpolateArray<unsigned long>); retail 0x00B22FA8..0x00B22FE9 expands it (`fild` + 2^32 fix-up per end, `fstp ; fld ; fistp dword`); the row grades RELOCATION_MATCH with it. |
