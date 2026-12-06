// CTCTargeted::IsZTargetable() const -- true when the component has targeting flags, is targetable, and carries the Z-targeting flag (0x20)
// Leaf: ?IsZTargetable@CTCTargeted@@QBE_NXZ
// Name: Ego_r.pdb (donor 0x007E44D0, between IsTargetable and ReturnToDefaultTargetingFlags) + FableWin.pdb name sets; reloc_bindings binds
// this spelling at 0x007EA290 (witness 0x006A84F0). Agent DEF8 (2026-12-06, PRIORITY def10): respelt from the free stand-in
// ?CTCTargeted_IsZTargetable@@YI_NPAVCTCTargeted@@@Z onto the shared engine/CTCTargeted.h retail branch (Ego_r members TargetingFlags +0x0C,
// Targetable +0x10) with its existing FABLE_RETAIL_CTCTARGETED_ISZTARGETABLE_DECL opt-in (declaration only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EA290, length 24 bytes. The flag value 0x20 is read from the bytes (its ETargetingType
// enumerator name is not on disk).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCTARGETED_ISZTARGETABLE_DECL
#include "engine/CTCTargeted.h"

bool CTCTargeted::IsZTargetable() const
{
    if (TargetingFlags != 0 && Targetable && (TargetingFlags & 0x20) != 0)
        return true;
    return false;
}
