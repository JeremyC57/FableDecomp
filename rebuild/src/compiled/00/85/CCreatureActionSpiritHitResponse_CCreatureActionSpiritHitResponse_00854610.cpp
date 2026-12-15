// CCreatureAction_SpiritHitResponse::CCreatureAction_SpiritHitResponse(CThingCreatureBase&, const C3DVector&) -- base CCreatureActionBase(owner, zeroed CSoundPair, 0, 0), own vtable (0x01275B34), the hit direction at +0xa8 copied from the pointer argument
// Leaf: ??0CCreatureAction_SpiritHitResponse@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00854610, length 80 bytes.
// Callees: CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, const CSoundPair&, long, long) @ 0x00693C70.
// Shape: the sound pair is zeroed by its inline constructor (register-zeroed stack stores; the two zero arguments come from the
// same register); the pointer argument is loaded after the base call, the three floats copied one register each after the vtable
// store (init-list member after the base; the memberwise copy constructor gives one register per dword, a POD would go through a re-based pointer). Retail CCreatureActionBase is 0xa8 bytes (PDB 0xb4): `this` is modelled locally. `ret 8`.
class CThingCreatureBase;
#include "engine/C3DVector.h"
class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (register-zeroed stack stores)
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};
class CCreatureActionBase { public:                // retail sizeof 0xa8
    virtual void v00();
    unsigned char _body[0xa8 - 4];
    CCreatureActionBase(CThingCreatureBase& owner, const CSoundPair& sound, long interruptionGroup, long interruptionPriority);   // 0x00693C70 (NF181 q11676: creature by reference, Ego_r.pdb 0x0051B2E0 + FableWin.pdb 0x01DB5A50)
};

class CCreatureAction_SpiritHitResponse : public CCreatureActionBase { public:   // vtable 0x01275B34
    C3DVector m_hitDirection;               // +0xa8
    virtual void v00();
    CCreatureAction_SpiritHitResponse(CThingCreatureBase& owner, const C3DVector& direction);
};

CCreatureAction_SpiritHitResponse::CCreatureAction_SpiritHitResponse(CThingCreatureBase& owner, const C3DVector& direction)
    : CCreatureActionBase(owner, CSoundPair(), 0, 0)
    , m_hitDirection(direction)
{
}