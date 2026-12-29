// CTCLightningOrb::~CTCLightningOrb() -- destroy the lightning orb component: the PSpline counted pointer, the PDef def pointer (released and cleared), the PTarget and PParent intelligent pointers, then ~CTCBase
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DCEDD, length 56 bytes (the plain `??1`).
// Leaf: ??1CTCLightningOrb@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CCountedPointer<NBBBMaths::CLinearSpline>::~CCountedPointer @ 0x004D76B8 (out of line, `this` in ecx; manifest
// label "_Dest_val<...>" propagated), the def's virtual slot 1 (Destroy, when its count drops to zero),
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (x2), CTCBase::~CTCBase @ 0x00686830 (tail jump).
// Layout: as the constructor 0x004DB4D7 (PParent +0x0c, PTarget +0x14, PDef +0x1c, Timer +0x20, LifeTime +0x24,
// NumFramesForSplineTraversal +0x28, PSpline +0x2c), engine/CTCLightningOrb.h.
// Shape: the CTCLightningNode destructor's (0x004E769F): no vptr reset (the class declares no destructor), members destroyed
// in reverse order, the def pointer's expanded destructor releasing through the def object and clearing with
// `and dword ptr [esi+1Ch],0` (size-optimised TU); the use in DestroyLightningOrb makes the compiler write the `??1`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCLIGHTNINGORB_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#pragma optimize("s", on)
class CBaseObject;
class CBaseObjectPointer;
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CThing.h"
class CLightningOrbDef;
#include "engine/CDefPointer.h"
#include "engine/CLightningOrbDef.h"
// Fidelity: scaffolding, not retail. The class text of the two members, compiled for size as their homes 0x004D6BD8 and 0x004D9B6F are; the destructor below expands them.
template<> inline void CDefPointer<const CLightningOrbDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> inline CDefPointer<const CLightningOrbDef>::~CDefPointer() { Release(); }
#include "engine/CTCLightningOrb.h"

namespace {
void DestroyLightningOrb(CTCLightningOrb* orb)   // Fidelity: scaffolding, not retail; its use makes the compiler write the implicit destructor
{
    orb->CTCLightningOrb::~CTCLightningOrb();
}
}
#pragma optimize("", on)
