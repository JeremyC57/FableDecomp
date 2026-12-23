// NCreatureAction::CActionEventShot::CActionEventShot() -- an unfinished CActionEventShot action event
// Leaf: ??0CActionEventShot@NCreatureAction@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006921F0, 22 bytes, thiscall, plain `ret`.
// Identity (proven): it stores vtable 0x0125C13C (RTTI .?AVCActionEventShot@NCreatureAction@@); FableWin.pdb
//   ??0CActionEventShot@NCreatureAction@@QAE@XZ. The manifest's "CGameJoystickManager::CGameJoystickManager" is propagated.
// Callees: CBaseClass::CBaseClass() 0x0099A2D0.
// Shape (family M194, representative 0x00692170): the default constructor over the inline protected CActionEventBase()
//   (`Finished(false)`, its own out-of-line copy is 0x006920F0, family M193): base constructor call, the Finished store, then
//   this class's vtable (CActionEventBase's store is dead). Speed TU.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CCharString; class CCreatureActionBase; class CGameCameraManager; class CThingCreatureBase;
namespace NCreatureAction { class CActionEventBase; }
class CThingCreatureBase;
class CGameCameraManager;
namespace NCreatureAction {
class CActionEventBase : public CBaseClass {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Dispatch(CCreatureActionBase &) = 0;
    virtual CCharString GetHook() const = 0;
    virtual NCreatureAction::CActionEventBase *Alloc(long, CThingCreatureBase &, CGameCameraManager &) const = 0;
    virtual bool SetDataFromString(const CCharString &) = 0;

protected:
    CActionEventBase() : Finished(false) { }
public:
    virtual ~CActionEventBase();
    bool Finished;                                        // +0x04
    long ActivationFrame;                                 // +0x08
    CThingCreatureBase* PThing;                           // +0x0C
    CGameCameraManager* PCameraManager;                   // +0x10
};
class CActionEventShot : public CActionEventBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual NCreatureAction::CActionEventBase *Alloc(long, CThingCreatureBase &, CGameCameraManager &) const;
    virtual CCharString GetHook() const;
    virtual void Dispatch(CCreatureActionBase &);
protected:
    virtual bool SetDataFromString(const CCharString &);

public:
    CActionEventShot();
    virtual ~CActionEventShot();
};
CActionEventShot::CActionEventShot()
{
}
}