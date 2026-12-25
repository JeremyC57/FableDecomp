// CTCLightningOrb::~CTCLightningOrb() -- destroy the lightning orb component: the PSpline counted pointer, the PDef def pointer (released and cleared), the PTarget and PParent intelligent pointers, then ~CTCBase
// Leaf: ??1CTCLightningOrb@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DCEDD, length 56 bytes (the plain `??1`).
// Callees: CCountedPointer<NBBBMaths::CLinearSpline>::~CCountedPointer @ 0x004D76B8 (out of line, `this` in ecx), the def's virtual
// slot 1 (Destroy, when its count drops to zero), CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (x2),
// CTCBase::~CTCBase @ 0x00686830 (tail jump).
// Implicit destructor: Ego_r.pdb and FableWin.pdb flag ??1CTCLightningOrb@@UAE@XZ as compiler-generated, retail stores no class table
// of its own in it, and the implicit form is equal to retail's 56 bytes.
// Shape: members destroyed in reverse order, the def pointer cleared with
// `and dword ptr [esi+1Ch],0` (size-optimised TU).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCLIGHTNINGORB_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCLightningOrb.h"

template <> CCountedPointer<NBBBMaths::CLinearSpline>::~CCountedPointer();   // 0x004D76B8

namespace {
void EmitCTCLightningOrbDestructor(CTCLightningOrb* orb)   // emits the implicit destructor; not a retail function
{
    orb->CTCLightningOrb::~CTCLightningOrb();
}
}
