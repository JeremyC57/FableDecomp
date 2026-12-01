// CTCDParticleEmitter::OnDie  @ 006e0fa0
// Leaf: ?OnDie@CTCDParticleEmitter@@QAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct Sub14 {
};

class CThing;
// Naming (WN1D, wfn1 P4, 2026-12-01): callee-only rebind of the call at 0x006E0F10 to its PDB spelling (the target self row 0x006E0F10's
//   Leaf; Ego_r + FableWin ?SendDestructionCriteriaSound@CTCDParticleEmitter@@CIXAAVCThing@@@Z, as the landed 0x006E1080 binds it),
//   through a bodiless declaration on the row's own model (no layout change). Was the made-up ?Notify@Target4@@QAEXXZ on the parent
//   thing (Target4 = CThing); the private static __fastcall helper takes the thing by reference: the same `mov ecx,[esi+4]`.

class CTCDParticleEmitter { public:
    int      m0;     // +0x00
    CThing*  ParentThing;     // +0x04
    int      m8;     // +0x08
    int      mC;     // +0x0C
    int      ParticleTypeID;    // +0x10
    Sub14    m14;    // +0x14
    void OnDie();
 private: static void __fastcall SendDestructionCriteriaSound(CThing&); public:   // 0x006E0F10
};

void CTCDParticleEmitter::OnDie()
{
    if (((CBaseIntelligentPointer*)&(this->m14))->GetPItem())
        SendDestructionCriteriaSound(*this->ParentThing);
}