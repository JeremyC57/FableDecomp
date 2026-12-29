// CTCGatherPointBase::IsComponentSerialisable() const -- returns true
// Leaf: ?IsComponentSerialisable@CTCGatherPointBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0AE1, 3 bytes `mov al,1 ; ret`, thiscall; no direct callers.
// Identity: slot 23 of CTCGatherPointBase's vtable 0x012421E4 (and CTCGatherPointBuilding 0x01242264 / CTCGatherPointRadialArea 0x012422E4;
// CTCBase slot 23 IsComponentSerialisable); engine/CTCGatherPointBase.h already maps slot 23 to 0x004E0AE1; Ego_r.pdb + FableWin.pdb
// ?IsComponentSerialisable@CTCGatherPointBase@@UBE_NXZ. Packed with no padding after OnInitialActivate 0x004E0ADC, as its landed neighbours.
// Size mode: 0x004E0AE1 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "fable_compiler.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CTCGatherPointBase.h"
bool CTCGatherPointBase::IsComponentSerialisable() const
{
    return true;
}
