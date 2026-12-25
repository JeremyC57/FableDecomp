// Leaf: ??0CCreatureAction_DragonSwoop@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVC3DVector@@22@Z
// CCreatureAction_DragonSwoop::CCreatureAction_DragonSwoop(CThingCreatureBase*, const CCharString&, const C3DVector&, const C3DVector&, const C3DVector&) -- combat action (action code 150, silent sound pair) with the given animation and three swoop points
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4F40, length 143 bytes, `ret 14h` (five arguments). Vtable 0x012887D4.
// Callees: CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (manifest label
//          "CTCInGameMenu::SetPDef" is propagated).
// Shape: CSoundPair temporary zeroed from eax by its inline constructor; after the vtable store the animation name
//   argument is forwarded by reference, then the body copies each point into SwoopPoints[i]: a C3DVector POD
//   assignment addresses the element once with `lea` and copies three dwords through it.
// Layout: engine/CCreatureAction_DragonSwoop.h is the PDB build (SwoopPoints at +0x12c); the retail CCombatActionBase
//   is 0x114 bytes, so the array sits at +0x114 and the header is not used.
class CThingCreatureBase;
class CCharString;

class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

#include "engine/C3DVector.h"

class CCombatActionBase { public:                  // retail sizeof 0x114
    virtual void v00();
    unsigned char _body[0x114 - 4];
    // NF123 (2026-11-20, q6404): creature by reference, Ego_r.pdb ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z (0x00858030; was PAV).
    CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound);   // 0x00858030
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
};

class CCreatureAction_DragonSwoop : public CCombatActionBase { public:   // vtable 0x012887D4
    C3DVector SwoopPoints[3];               // +0x114 (PDB +0x12c)
    virtual void v00();
    CCreatureAction_DragonSwoop(CThingCreatureBase& owner, const CCharString& animation,
                                const C3DVector& point0, const C3DVector& point1, const C3DVector& point2);
};

CCreatureAction_DragonSwoop::CCreatureAction_DragonSwoop(CThingCreatureBase& owner, const CCharString& animation,
                                                         const C3DVector& point0, const C3DVector& point1, const C3DVector& point2)
    : CCombatActionBase(owner, 150, CSoundPair())
{
    SetCombatAnimation(animation);
    SwoopPoints[0] = point0;
    SwoopPoints[1] = point1;
    SwoopPoints[2] = point2;
}