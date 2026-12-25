// CSoundManagerLH::IsSoundPlaying() -- true as soon as one emitter reports the sample id playing (slot 22 IsSpecificSamplePlaying)
// Leaf: ?IsSoundPlaying@CSoundManagerLH@@UBE_NK@Z
// Name (agentSND, 2026-11-10): vtable slot 15 (+0x3C); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was CHandlerList_00a3ec30::Dispatch.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3EC30, length 54 bytes.
// Callees: the handler's virtual slot 22. The chunk label (CMessageEventManager::FindMostRecentMessage<IsOfType>) is propagated: this body walks a list of POINTERS at +0x4c and calls a virtual on each, so the class is named by address. Shape: `this` in edi, the node in esi, the event in ebx, the sentinel re-read for every pass, `xor al,al` / `mov al,1` tails, `ret 4`.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?IsSoundPlaying@CSoundManagerLH@@QAE_NPAX@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_STLP_LIST
#include "engine/CSoundManagerLH.h"

bool CSoundManagerLH::IsSoundPlaying(unsigned long sampleID) const
{
    for (std::list<CASoundEmitter*>::const_iterator it = Emitters.begin(); it != Emitters.end(); ++it)
        if ((*it)->IsSpecificSamplePlaying(sampleID))
            return true;
    return false;
}
