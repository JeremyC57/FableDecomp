// CWorld::SetAsStarting3DRendering -- note the frame the world started 3D rendering on (FrameStarted3DRendering = CWorld::GetFrame())
// Leaf: ?SetAsStarting3DRendering@CWorld@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047CFEE (`push esi ; mov esi,ecx ; call 0x0049D870 ; mov [esi+8Ch],eax ; pop esi ; ret`).
// Identity (DEF78, F-DEF77-2): FableWin.pdb ?SetAsStarting3DRendering@CWorld@@QAEXXZ 0x01AAB55B (one PDB: Ego_r.pdb inlines it in
//   CTCInventory*::CloseInventory / StartGameRendering, the same GetFrame store); Ego_r.pdb CWorld member FrameStarted3DRendering +0x8C
//   (struct_layouts_egor.tsv, offset 140). No retail caller (an out-of-line copy only). Was the propagated label
//   CAIStateGroup_BuyFromSeller::BoughtSomething (the real one is Ego_r 0x0093D4B0, +0x14, private).
// Callee: CWorld::GetFrame 0x0049D870 (static __fastcall).
// Model: engine/CWorld.h (FABLE_RETAIL_CWORLD) with the add-only opt-in FABLE_RETAIL_CWORLD_SETASSTARTING3DRENDERING_OUTOFLINE, which
//   declares the member out of line (its inline body is FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI's).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_SETASSTARTING3DRENDERING_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CWorld.h"

inline void CWorld::SetAsStarting3DRendering()
{
    FrameStarted3DRendering = GetFrame();
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
typedef void (CWorld::*FunctionPtr)();
FunctionPtr AddressOfFunction() { return &CWorld::SetAsStarting3DRendering; }
}
