// CSoundEmitterLH::CSoundEmitterLH(CSoundManagerLH* manager, const C3DVector& position) -- CBase, the owning manager at +4, this class's vtable, the position at +8..+0x10, an empty retail list at +0x14 (its sentinel node malloc'd inline), three flag bytes, the manager's next emitter number at +0x1c
// Leaf: ??0CSoundEmitterLH@@QAE@PAVCSoundManagerLH@@ABVC3DVector@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAC580, length 94 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, malloc @ 0x00BFEA0E (the 16-byte sentinel), the manager's counter @ 0x00A3E420 (`return Counter++;`
// on the manager's +0x50, descriptive name; its result at +0x1c).
// Owner: the only caller is CSoundManagerLH vtable slot 4 (0x00A3ECB0, vtable 0x0129D2C4), which passes its own `this` as the
// first argument (`push edi` = the manager) after its slot-6 test; 0x00A3E420 reads and bumps the manager's +0x50, beside the
// manager's own slot 1 0x00A3E430 (FINDINGS chunk 418). The catalog called the owner CGameScriptThing and the counter
// DecrementScriptCounter (a propagated label; the body increments).
// Vtable 0x0129E6EC = CSoundEmitterLH (rtti-vtables.tsv). Shape: the VC6 list constructor inlined (`mov [esi+14h],0 ; push 10h ; call malloc ; mov [eax],eax ;
// mov [eax+4],eax ; mov [esi+14h],eax`), the three bytes stored around the `add esp,4`, the manager re-read from +4 for the last call.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the class comes from engine/CSoundEmitterLH.h, the callee 0x00A3E420 has its own name AllocateSampleID. The self was ??0CSoundEmitterLH@@QAE@PAUCSoundManagerLH@@ABVC3DVector@@@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_CSOUNDEMITTERLH_CLASS
#include "engine/CSoundManagerLH.h"
#include "engine/CSoundEmitterLH.h"

CSoundEmitterLH::CSoundEmitterLH(CSoundManagerLH* manager, const C3DVector& position)
    : PManager(manager)
    , Position(position)
    , Positional(true), Playing(false), Active(false)
    , EmitterID(PManager->AllocateSampleID())
{
}
