// CSoundManagerLH::DestroyPEmitter() -- deactivate an emitter, then remove and delete it from the emitter list
// Leaf: ?DestroyPEmitter@CSoundManagerLH@@UAEXPAVCASoundEmitter@@@Z
// Name (agentSND, 2026-11-10): vtable slot 5 (+0x14); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_5.
// Retail: Fable.exe @ 0x00A3EB60, 82 bytes (`ret 4`; vtable 0x0129D2C4 slot 5).
// Callees: the sound's virtual slots 2 (+0x08, no arguments) and 0 (the scalar deleting destructor,
//          `push 1 ; call [edx]`), free 0x00BFEA14 (the STLport list node).
// Label: the manifest's "CTCTextureDecal::DeleteDecal" is propagated; rtti-vtables.tsv puts this body in
// slot 5 of CSoundManagerLH (the landed vfunc_6/vfunc_10 0x00A3EC70/0x00A3EC90 read the same 4-byte
// STLport list at +0x4C).
// Shape: the erase loop of CTCTextureDecal::DeleteDecal (0x0070A430) over list<CSoundObjectLH*>;
//        `delete sound` has NO null test because `sound` was dereferenced first (VC7.1 drops the
//        test after the slot-2 call); the sound stays in ebx across the loop.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?DestroyPEmitter@CSoundManagerLH@@QAEXPAUCSoundObjectLH@@@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_STLP_LIST
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::DestroyPEmitter(CASoundEmitter* emitter)
{
    emitter->Deactivate();
    for (std::list<CASoundEmitter*>::iterator it = Emitters.begin(); it != Emitters.end(); ) {
        if (*it == emitter) {
            delete emitter;
            it = Emitters.erase(it);
        } else {
            ++it;
        }
    }
}
