// CThingPhysical::IsFragile() const -- a physical thing is not fragile by default (CThingPhysical vftable 0x01244E84 slot 54)
// Leaf: ?IsFragile@CThingPhysical@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005297A0, 3 bytes: `xor al,al ; ret`.
// Agent BEH20 (2026-12-06, PRIORITY beh20, the CThingPhysical cascade): respelled from the stand-in `?Get@T@@QAE_NXZ` (local struct T) to
// FableWin.pdb ?IsFragile@CThingPhysical@@UBE_NXZ (one PDB set; FableWin 0x01D3E490), the public const virtual engine/CThingPhysical.h
// declares under FABLE_RETAIL_CTHING_ORIGINAL_VTABLE (slots 46..59 in retail order; 54 = 0x005297A0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CThingPhysical.h"

bool CThingPhysical::IsFragile() const
{
    return false;
}
