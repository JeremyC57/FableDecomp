// NCreatureAction::CActionEventCameraShake::Alloc(long, CThingCreatureBase&, CGameCameraManager&) const -- allocate a new camera-shake event for an action instance
// Leaf: ?Alloc@CActionEventCameraShake@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00695480, length 71 bytes (+ int3 padding), `ret 0Ch`, vtable 0x0125C0FC slot 3.
// Callees: operator new @ 0x00BFEA1A (0x20 bytes), CBaseClass::CBaseClass @ 0x0099A2D0. Vtable 0x0125C0FC.
// Name: FableWin.pdb `?Alloc@CActionEventCameraShake@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z`
//   (the manifest "vfunc_3" is the third virtual after the dtor). Layout: Ego_r.pdb CActionEventBase {vptr, Finished +4,
//   ActivationFrame +8, PThing +0xc, PCameraManager +0x10}; CActionEventCameraShake adds Strength +0x14, Length +0x18, Global +0x1c.
// Shape: `new` with its null test, then the inlined (activationFrame, thing, camera) constructor: the base members are stored
//   BEFORE this class's vtable store, so they belong to an inlined `__declspec(novtable)` CActionEventBase ctor (landed twin
//   model 0x006955F0); Strength/Length are left uninitialised and Global is cleared in the derived ctor.
// P4A_R11B5: the return type is the PDB's class CActionEventBase* (PAV; was the struct PAU), so the self is the two-PDB
//   ?Alloc@CActionEventCameraShake@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z (R11b + R11c: vftable 0x0125C0FC slot 3, common base
//   NCreatureAction::CActionEventBase slot 3 = _purecall, sibling anchor 0x006955D0 ?Alloc@CActionEventExplosion@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z).
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CCharString; class CCreatureActionBase; class CGameCameraManager; class CThingCreatureBase;
namespace NCreatureAction { class CActionEventBase; }

class CThingCreatureBase;
class CGameCameraManager;
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

namespace NCreatureAction {
class __declspec(novtable) CActionEventBase : public CBaseClass {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Dispatch(CCreatureActionBase &) = 0;
    virtual CCharString GetHook() const = 0;
    virtual NCreatureAction::CActionEventBase *Alloc(long, CThingCreatureBase &, CGameCameraManager &) const = 0;
    virtual bool SetDataFromString(const CCharString &) = 0;

public:
    bool Finished;                                 // +0x04
    long ActivationFrame;                          // +0x08
    CThingCreatureBase* PThing;                    // +0x0c
    CGameCameraManager* PCameraManager;            // +0x10
    CActionEventBase(long activationFrame, CThingCreatureBase& thing, CGameCameraManager& camera)
        : CBaseClass(), Finished(false), ActivationFrame(activationFrame), PThing(&thing), PCameraManager(&camera) { }
};

struct CActionEventCameraShake : CActionEventBase {   // vtable 0x0125C0FC
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual NCreatureAction::CActionEventBase *Alloc(long, CThingCreatureBase &, CGameCameraManager &) const;
    virtual CCharString GetHook() const;
    virtual void Dispatch(CCreatureActionBase &);
protected:
    virtual bool SetDataFromString(const CCharString &);
public:
    long Strength;                                 // +0x14 EQuakeStrength
    long Length;                                   // +0x18 EQuakeLength
    bool Global;                                   // +0x1c
    CActionEventCameraShake(long activationFrame, CThingCreatureBase& thing, CGameCameraManager& camera)
        : CActionEventBase(activationFrame, thing, camera)
    {
        Global = false;
    }
};
}

NCreatureAction::CActionEventBase* NCreatureAction::CActionEventCameraShake::Alloc(long activationFrame,
    CThingCreatureBase& thing, CGameCameraManager& camera) const
{
    return new CActionEventCameraShake(activationFrame, thing, camera);
}