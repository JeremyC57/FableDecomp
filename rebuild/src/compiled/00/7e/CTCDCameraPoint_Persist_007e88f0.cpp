// CTCDCameraPoint::OnSerialise(CPersistContext& context, bool) -- when the context is not saving, transfer the flags CutInto, CutOutOf and TestAngleBeforeActivation (default false) and the point type (default 0)
// Leaf: ?OnSerialise@CTCDCameraPoint@@UAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E88F0, length 138 bytes (`ret 8`). Vtable 0x0123EC3C (CTCDCameraPoint) slot 1, the
// persist hook (catalog "vfunc_1").
// Callees: CPersistContext::Transfer<bool>(name, value, default) @ 0x004045C0 (x3), CPersistContext::Transfer<long> @ 0x00410BE0.
// Strings: "CutInto" 0x01269C70, "CutOutOf" 0x01269C64, "TestAngleBeforeActivation" 0x01269C48, "PointType" 0x01270C20.
// Layout: Ego_r.pdb CTCDCameraPoint (0x14): CutInto +0xC, CutOutOf +0xD, TestAngleBeforeActivation +0xE, Type +0x10
// (ECameraPointType). The context's mode word sits at +0x18.
// Shape: each `false` / `0` default is a fresh temporary bound to the const reference and homed in the dead first-argument
// slot (the context is already in edi); the enum goes through a long local transferred and then stored.
#include "engine/CTCDCameraPoint.h"
#include "engine/CPersistContext.h"

void CTCDCameraPoint::OnSerialise(CPersistContext& context, bool)
{
    if (!context.IsSaving()) {
        context.Transfer("CutInto", CutInto, false);
        context.Transfer("CutOutOf", CutOutOf, false);
        context.Transfer("TestAngleBeforeActivation", TestAngleBeforeActivation, false);
        long type;
        context.Transfer<long>("PointType", type, 0);
        Type = static_cast<ECameraPointType>(type);
    }
}
