// CSoundManagerLH::GetNoFreeEmitters() -- the number of emitters still free (limit minus listed)
// Leaf: ?GetNoFreeEmitters@CSoundManagerLH@@UBEKXZ
// Name (agentSND, 2026-11-10): vtable slot 10 (+0x28); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_10.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3EC90, length 30 bytes (32 with padding).
// Vtable 0x0129D2C4 (CSoundManagerLH, rtti-vtables.tsv) slot 10; its sibling slot 6 (0x00A3EC70) tests
// `count < limit` from the same walk.
// Shape: the list is the 4-byte STLport one (+0x4c holds the sentinel node pointer); its size() is the SGI
// `__distance` walk (`first = first->next` then `++n`, the loop head aligned with `lea esp,[esp]`), the
// sentinel kept in edx and the count in esi; the limit is loaded into eax and the count subtracted.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?GetNoFreeEmitters@CSoundManagerLH@@UAEKXZ.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CASOUNDMANAGER_BASE_MEMBERS
#include "engine/CSoundManagerLH.h"

unsigned long CSoundManagerLH::GetNoFreeEmitters() const
{
    return EmitterLimit - Emitters.size();
}
