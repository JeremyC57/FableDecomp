// CWorld::SetAsPaused(bool paused) -- sets the world's pause flag (Paused +0xA4) when it changes
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049D8F0 (`cmp al,[ecx+0A4h] ; je ; mov [ecx+0A4h],al`, `ret 4`).
// Leaf: ?SetAsPaused@CWorld@@IAEX_N@Z
// Name (NF493 / NF494 R493-1; header port HP2, 2026-11-29): Ego_r.pdb + FableWin.pdb ?SetAsPaused@CWorld@@IAEX_N@Z (protected, bool);
//   the table binds it here (witness 0x00629DA0). Was the generated ?SetAsPaused@CWorld@@QAEXD@Z (public, char).
// Model: the shared engine/CWorld.h, whose protected inline SetAsPaused (chunk 734) every includer emits as a pick-any COMDAT
//   (0x004A2F10, 0x004A5A40, 0x004A3740). The retail function is the out-of-line copy of that inline body, so this row emits it
//   pick-any too (GOTCHAS nf86 / nf88: the member is protected, so the helper is a never-instantiated derived class). The header's
//   default body compares `Paused != paused` and emits `cmp [ecx+0A4h],al` (DIFFER 21v21; its includers' unreferenced copies are NEQ
//   here for that reason); the opt-in FABLE_RETAIL_CWORLD_SETASPAUSED_OUTOFLINE gives the retail `cmp al,[ecx+0A4h]` order.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_SETASPAUSED_OUTOFLINE    // HP2 opt-in: the retail operand order of this out-of-line copy
#include "engine/CWorld.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared inline CWorld::SetAsPaused so this object emits it out of line as
// a pick-any COMDAT (retail 0x0049D8F0 is that out-of-line copy). Internal to this TU; never instantiated, never called.
class CReferenceSetAsPaused : public CWorld {
public:
    static void (CWorld::* Reference())(bool);
};
// Out of class, so it is an ordinary (not inline) function that VC7.1 compiles even though nothing calls it (the 0x008C1600 form).
void (CWorld::* CReferenceSetAsPaused::Reference())(bool)
{
    return &CReferenceSetAsPaused::SetAsPaused;
}
}
