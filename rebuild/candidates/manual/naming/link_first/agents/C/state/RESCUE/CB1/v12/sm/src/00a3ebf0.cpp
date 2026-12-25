// CSoundManagerLH::StopSound() -- stop a playing sample id on every 3-D emitter, then on the 2-D emitter (their slot 9 StopSpecificSample)
// Leaf: ?StopSound@CSoundManagerLH@@UAEXK@Z
// Name (agentSND, 2026-11-10): vtable slot 14 (+0x38); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was CEngineManager_00a3ebf0::RemoveMap.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3EBF0, length 49 bytes.
// Callees: virtual slot 9 (+0x24) on each listener (the object at node+8) and on the object at +0x44. Shape: the argument is loaded into ebx before the
// loop; the node runs in esi, the listener straight into ecx; the loop test re-reads the sentinel (`cmp esi,[edi+4Ch]`); the final call reuses ebx.
// The chunk label "CEngineManager::RemoveMap" is propagated (the CEngineManager list sits at +4); the class is named by address.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?StopSound@CSoundManagerLH@@QAEXPAX@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_STLP_LIST
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::StopSound(unsigned long sampleID)
{
    for (std::list<CASoundEmitter*>::iterator it = Emitters.begin(); it != Emitters.end(); ++it)
        (*it)->StopSpecificSample(sampleID);
    Emitter2D->StopSpecificSample(sampleID);
}
