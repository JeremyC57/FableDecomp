// CTCGatherPointBase::HasFrameUpdate() const -- returns true
// Leaf: ?HasFrameUpdate@CTCGatherPointBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0AD9, thiscall, `ret`.
// Identity: slot 8 of CTCGatherPointRadialArea's vtable 0x012422E4 (defined here: the slot holds this body in 3 vtable(s), all of CTCGatherPointBase or derived); the Xbox 360 Test PDB virtual order (third source) aligned on 12 TLC-named slots of that vtable puts HasFrameUpdate(void) at this slot; Ego_r/FableWin name set: ?HasFrameUpdate@CTCGatherPointBase@@UBE_NXZ; `ret` matches the signature.
// Header: engine/CTCGatherPointBase.h (opt-ins as in the landed row CTCGatherPointBase_OnInitialActivate_004e0adc.cpp).
// Size mode: 0x004E0AD9 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "fable_compiler.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CTCGatherPointBase.h"
bool CTCGatherPointBase::HasFrameUpdate() const
{
    return true;
}
