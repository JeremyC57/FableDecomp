// CSoundManagerLH::Create3DEmitter() -- when an emitter can be allocated, create a 3-D CSoundEmitterLH at the position, list it and activate it
// Leaf: ?Create3DEmitter@CSoundManagerLH@@UAEPAVCASoundEmitter@@ABVC3DVector@@@Z
// Name (agentSND, 2026-11-10): vtable slot 4 (+0x10); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_4.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe @ 0x00A3ECB0, 119 bytes (+ int3 padding), thiscall `ret 4`. Slot 4 of the CSoundManagerLH vtable
//   0x0129D2C4 (the vtable's only reference to the function; landed siblings vfunc_1/5/6 0x00A3E430/0x00A3EB60/
//   0x00A3EC70 use the same layout).
// Callees: CanAllocateEmitter (+0x18; "below the entry limit", tested as a bool in al), operator new 0x00BFEA1A (0x20 bytes),
//   CSoundEmitterLH::CSoundEmitterLH(owner, position) 0x00AAC580 (landed), malloc 0x00BFEA0E (the 12-byte list node),
//   the emitter's slot 1 (+0x04).
// Label: catalog "PrimitiveStats_EnumerateAndInsert" is a fold label; the sound module is absent from the PDBs, so the
//   slot keeps the lane's vfunc_N name.
// Shape: `new` with its null arm (`xor ebx,ebx`); STLport list push_back = insert(end(), x) inline (end() read before
//   the node is malloc'd, placement-new null test on &node->_M_data, the four link stores); back() re-reads the
//   sentinel for both the slot-1 call and the return value; the `return 0` written last keeps its block at the end.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot 4 of the class table 0x0129D2C4 with the type of the base (engine/CASoundManager.h). The self was ?Create3DEmitter@CSoundManagerLH@@UAEPAVCSoundEmitterLH@@ABVC3DVector@@@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSOUNDEMITTERLH_CLASS
#include "engine/CSoundManagerLH.h"
#include "engine/CSoundEmitterLH.h"

CASoundEmitter* CSoundManagerLH::Create3DEmitter(const C3DVector& position)
{
    if (CanAllocateEmitter()) {
        Emitters.push_back(new CSoundEmitterLH(this, position));
        Emitters.back()->Activate();
        return Emitters.back();
    }
    return 0;
}
