// CHitParameters::IsPlayGetHitResponse(CThing* target) -- when the override flag (+0x21) is set, the stored answer (+0x20); else false when the shot definition (+0x48) exists and cannot be hit by a melee strike (0x00815270); else true when there is no target, the target's +0x91 bit 0 is set, or the target plays hit responses (0x0085EE90, `__fastcall`)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008685A0, length 80 bytes.
// Shape: byte loads, the shared `xor al,al` / `mov al,1` tails, `ret 4`.
// Leaf: ?IsPlayGetHitResponse@CHitParameters@@QBE_NPBVCThing@@@Z
// (Ego_r.pdb / FableWin.pdb, public const: the engine/CHitParameters.h declaration. NF551 moved the body off the row-local
// CHitParameters model onto the header class: PlayHitResponse +0x20, PlayHitResponseOverrideSet +0x21, PHitLocation +0x48 (the
// header's offsets, both branches). The two callees keep the spellings HEAD binds (the hit location's 0x00815270 and the
// `__fastcall` 0x0085EE90 through the same row-local views), so no callee pair changes.)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThing.h"
#include "engine/CHitParameters.h"

struct CThing_008685a0 {
    unsigned char _pad[0x91];
    unsigned char m_91_0 : 1;                      // +0x91 bit 0
    unsigned char m_91_1 : 7;
};
struct CTCShotDefinitionBase {
    bool CanBeHitByMeleeStrike();                  // 0x00815270
};
bool __fastcall IsPlayHitResponse_0085ee90(CThing_008685a0* thing);   // 0x0085EE90

bool CHitParameters::IsPlayGetHitResponse(const CThing* target) const
{
    if (PlayHitResponseOverrideSet)
        return PlayHitResponse;
    if (PHitLocation && !reinterpret_cast<CTCShotDefinitionBase*>(PHitLocation)->CanBeHitByMeleeStrike())
        return false;
    CThing_008685a0* thing = (CThing_008685a0*)target;
    if (!thing || thing->m_91_0 || IsPlayHitResponse_0085ee90(thing))
        return true;
    return false;
}
