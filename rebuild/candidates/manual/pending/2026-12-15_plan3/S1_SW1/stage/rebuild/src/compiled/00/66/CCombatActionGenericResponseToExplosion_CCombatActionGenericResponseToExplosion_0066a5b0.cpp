// CCombatAction_GenericResponseToExplosion::CCombatAction_GenericResponseToExplosion(CThingCreatureBase&, CThing&, const C3DVector&, const C3DVector&) -- constructor
// Leaf: ??0CCombatAction_GenericResponseToExplosion@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVC3DVector@@2@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066A5B0, 160-byte slot (157 bytes of code).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
//          CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: the base constructor takes the owner, action code 250 (0xfa) and a zeroed two-dword CSoundPair
// temporary in the 8-byte frame; then this class's vtable 0x0125AEDC; the PExplosion member
// (CIntelligentPointer<CThing>, vtable 0x01238C6C) is built inline (base ctor, vtable, SetPItem(explosion));
// PointOfHit and HitDir are copied word by word from the two vector references; FlipFacing is cleared
// last. Retail offsets = PDB header offsets - 0x18 (the retail CCombatActionBase is 0x114 bytes, the PDB
// build 0x12c), so a local model replaces engine/CCombatAction_GenericResponseToExplosion.h.
class CThingCreatureBase;
class CThing;
class CBaseObject;

#include "engine/C3DVector.h"

class CSoundPair { public:
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};

template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) { SetPItem((CBaseObject*)item); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
};

class CCombatActionBase { public:                  // retail sizeof 0x114
    virtual void v00();
    unsigned char _body[0x114 - 4];
    // NF123 (2026-11-20, q6404): creature by reference, Ego_r.pdb ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z (0x00858030; was PAV).
    CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound);   // 0x00858030
};

class CCombatAction_GenericResponseToExplosion : public CCombatActionBase { public:   // vtable 0x0125AEDC
    CIntelligentPointer<CThing> PExplosion;  // +0x114
    float PointOfHit_X;                     // +0x11c
    float PointOfHit_Y;                     // +0x120
    float PointOfHit_Z;                     // +0x124
    float HitDir_X;                         // +0x128
    float HitDir_Y;                         // +0x12c
    float HitDir_Z;                         // +0x130
    bool FlipFacing;                        // +0x134
    virtual void v00();
    CCombatAction_GenericResponseToExplosion(CThingCreatureBase& owner, CThing& explosion,
                                             const C3DVector& pointOfHit, const C3DVector& hitDir);
};

CCombatAction_GenericResponseToExplosion::CCombatAction_GenericResponseToExplosion(CThingCreatureBase& owner, CThing& explosion,
                                                                                   const C3DVector& pointOfHit, const C3DVector& hitDir)
    : CCombatActionBase(owner, 250, CSoundPair()),
      PExplosion(&explosion),
      PointOfHit_X(pointOfHit.X), PointOfHit_Y(pointOfHit.Y), PointOfHit_Z(pointOfHit.Z),
      HitDir_X(hitDir.X), HitDir_Y(hitDir.Y), HitDir_Z(hitDir.Z),
      FlipFacing(false)
{
}