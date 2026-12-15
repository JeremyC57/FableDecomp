// CThingPhysicalSwitch::Create(long, const C3DVector&, long, const CCharString&) -- allocate a physical-switch thing through its class allocator, construct it (untriggered, game-object base with the script name), place its physics component at the position with the identity axes, and activate it; null on any failure
// Leaf: ?Create@CThingPhysicalSwitch@@SIPAV1@JABVC3DVector@@JABVCCharString@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083DBE0, 158 bytes, static __fastcall (ecx = def index, edx = position), `ret 8`.
// Identity: ?Create@CThingPhysicalSwitch@@SIPAV1@JABVC3DVector@@JABVCCharString@@@Z (Ego_r.pdb). The object comes from
//   CThingPhysicalSwitch::Alloc() 0x0052AD50; the protected ConstructFromParams(long, const C3DVector&, long, const
//   CCharString&) is inline here: Triggered (+0xd0) = false, then CThingGameObject::ConstructFromParams 0x008388D0 with
//   flags 1, no creators and the final flag set. The manifest label is the bare "Create".
// Callees: CThingPhysicalSwitch::Alloc() 0x0052AD50, CThingGameObject::ConstructFromParams(long, const C3DVector&, long,
//   unsigned long, const CCharString&, CThingPhysical*, CThingPhysical*, bool) 0x008388D0 (landed),
//   CTCParamsPhysicsBase::CTCParamsPhysicsBase(const C3DVector&, const CRightHandedSet&) 0x006A06E0, the physics
//   component's slot 3 (+0x0C, ConstructFromParams(const CTCParamsPhysicsBase&)), the params' destructor 0x0099A300,
//   CThing::DoActivationSequence() 0x004C9CA0.
// Layout: retail CThing PhysicsTC at +0x60 (PDB +0x70); CThingPhysicalSwitch::Triggered +0xd0 (PDB +0xe8, as the landed
//   CThingPhysicalSwitch rows); CRightHandedSet = Up (0,0,1) + Forward (0,1,0); the params object is vptr + Position +
//   CRightHandedSet (0x28 bytes). Local model; the physics component pointer is the engine CTCPhysicsBase dispatched
//   through a method-only adapter (the landed CThingDeadCreature::Create 0x00835C80 model).
// Shape: the CThingHolySite::Create 0x0083BBF0 body with the switch's inline ConstructFromParams (the Triggered store is
//   scheduled among the base call's argument pushes; the two creator zeros come from the zero register ebp).
#include "engine/CTCPhysicsBase.h"

#include "engine/C3DVector.h"
// PLAN3 N1 round 4 (kit N1_TCP): the params classes from the shared header (Ego_r / FableWin: implicit ~CTCParamsPhysicsBase and
//   ~CTCParamsBase, so the temporary's destruction calls ~CBaseClassNonCopyable 0x0099A300 directly, as retail does); the default
//   CRightHandedSet is the identity axes, and the params ctor body stays out of line (0x006A06E0).
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS      // GetRight in components (this TU has no C3DVector operator^; unused here)
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_CTOR_BODY
#include "engine/CTCParamsPhysicsBase.h"
struct CTCPhysicsMethods {                               // method-only adapter over the engine CTCPhysicsBase
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void ConstructFromParams(const CTCParamsPhysicsBase& params);   // slot 3 (+0x0C)
};

class CThingPhysical;
class CCharString { public: void* m_pData; };

class CThing {
public:
    virtual void v000();
    unsigned char   _pad04[0x5c];
    ::CTCPhysicsBase* PhysicsTC;                         // +0x60 (PDB +0x70)
    unsigned char   _pad64[0x34];
    bool DoActivationSequence();                         // 0x004C9CA0
};

class CThingGameObject : public CThing {
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& pos, long player, unsigned long flags, const CCharString& scriptName,
                             CThingPhysical* creator, CThingPhysical* originalCreator, bool a8);   // 0x008388D0
    unsigned char _body98[0xd0 - 0x98];
};

class CClass;

class CThingPhysicalSwitch : public CThingGameObject {
public:
    static CClass* __fastcall Alloc();                   // 0x0052AD50
    static CThingPhysicalSwitch* __fastcall Create(long defIndex, const C3DVector& pos, long player, const CCharString& scriptName);
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& pos, long player, const CCharString& scriptName)
    {
        Triggered = false;
        return CThingGameObject::ConstructFromParams(defIndex, pos, player, 1, scriptName, 0, 0, true);
    }
    bool          Triggered;                             // +0xd0 (PDB +0xe8)
    unsigned char _bodyd1[3];
};

CThingPhysicalSwitch* __fastcall CThingPhysicalSwitch::Create(long defIndex, const C3DVector& pos, long player, const CCharString& scriptName)
{
    CThingPhysicalSwitch* p = (CThingPhysicalSwitch*)Alloc();
    CThingPhysicalSwitch* result = 0;
    if (p && p->ConstructFromParams(defIndex, pos, player, scriptName)) {
        ::CTCPhysicsBase* physics = p->PhysicsTC;
        reinterpret_cast<CTCPhysicsMethods*>(physics)->ConstructFromParams(CTCParamsPhysicsBase(pos, CRightHandedSet()));
        if (p->DoActivationSequence())
            result = p;
    }
    return result;
}