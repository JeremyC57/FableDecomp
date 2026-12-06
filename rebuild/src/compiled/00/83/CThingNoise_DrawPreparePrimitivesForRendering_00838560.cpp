// CThingNoise::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- a noise thing prepares no primitives: returns true
// Leaf: ?DrawPreparePrimitivesForRendering@CThingNoise@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00838560, 5 bytes, thiscall: `mov al,1 ; ret 4`. ??_7CThingNoise 0x01272EE4 slot 36
//   (CThing's slot 36 is ?DrawPreparePrimitivesForRendering@CThing@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z).
// Agent BEH23 (2026-12-06, the 0x004C9030 unit): respelt from the made-up ?DrawPreparePrimitivesForRendering@CThingNoise@@QAE_NH@Z (a local
//   non-virtual model taking int) to the Ego_r.pdb 0x0082C360 + FableWin.pdb 0x02802AD0 spelling (public virtual) through
//   engine/CThingNoise.h FABLE_RETAIL_CTHINGNOISE_OVERRIDES, so the ctor's ??_7CThingNoise slot 36 binds this row's self.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHINGNOISE_OVERRIDES
#include "fable_string.h"
#include "engine/CThingNoise.h"

bool CThingNoise::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& prepareInfo)
{
    return true;
}
