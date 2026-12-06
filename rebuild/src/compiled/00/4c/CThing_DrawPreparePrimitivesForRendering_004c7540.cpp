// CThing::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- for a drawable thing that is not in limbo, let the
// thing's driver component (if any) prepare its primitives (CTCBase::DrawPreparePrimitivesForRendering, vftable slot 11, +0x2C);
// returns whether the thing was eligible.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7540, 50 bytes. CThing vftable 0x01239ABC slot 36.
// Name: Ego_r.pdb + FableWin.pdb ?DrawPreparePrimitivesForRendering@CThing@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z (public virtual),
// declared by the shared engine/CThing.h FABLE_RETAIL_CTHING_ORIGINAL_VTABLE model; DrawIsDrawable is its slot 27 (+0x6C). The driver
// test and reference are FableWin's inline ?HasTCDriver@CThing@@QBE_NXZ / ?GetTCDriver@CThing@@QAEAAVCTCDriverBase@@XZ
// (FABLE_RETAIL_CTHING_TCDRIVER); the component virtual is engine/CTCBase.h's slot 11.
// Agent BEH14 port: the row-local CThing / CTCDriverBase models (and the QAE CRenderContext* stand-in spelling) are gone.
// Shape: InLimbo is bit 5 of the +0x91 flag byte (`test byte ptr [esi+91h],20h`); PTCDriver +0x5C null-tested in ecx.
// Leaf: ?DrawPreparePrimitivesForRendering@CThing@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_TCDRIVER
#include "fable_string.h"
#include "engine/CTCBase.h"
#include "engine/CTCDriverBase.h"
#include "engine/CThing.h"

bool CThing::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (InLimbo || !DrawIsDrawable())
        return false;
    if (HasTCDriver())
        GetTCDriver().DrawPreparePrimitivesForRendering(info);
    return true;
}
