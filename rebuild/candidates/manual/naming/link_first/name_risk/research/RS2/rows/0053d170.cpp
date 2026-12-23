// Leaf: ?AddChildDynamically@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// NUISystem::CMenuEntry::AddChildDynamically(CCountedPointer<CComponent>&) -- query the child's type (result unused) and hand it to the base AddChildDynamically
// Retail 0x0053D170, 31 bytes (vtable 0x0124662C slot 60). Callees: child->GetType (slot 65, +0x104; the release build
// keeps the virtual call of a compiled-out type check), CChangingStateComponent::AddChildDynamically 0x0052CAB0.
// Name: Ego_r.pdb ?AddChildDynamically@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z.
#define FABLE_RETAIL_CCLICKABLE
#include "fable_compiler.h"
#include "engine/NUISystem_CClickable.h"
#include "stlport/fable_containers.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; class CActionParam; class CComponent; enum EEvent; }
#ifndef _MSC_VER
#define __forceinline inline
#endif
// CUIDef is a CIVCountedPointee: vtable at +0 (slot 1 = delete-self), reference count at +4 held in a
// second (non-polymorphic) base, so the release is `add eax,4 ; dec [eax]` on that subobject.
// Retail CUIDef::PCStyle sits at +0x221 (donor PDB +0x255; see landed 0x0053D3B0 / 0x0053DDD0).
struct CIVRefCount { long RefCount; void DecRef() { --RefCount; } long GetRefCount() const { return RefCount; } };
struct CIVDeletable { virtual void Slot0() = 0; virtual void DeleteSelf() = 0; };
struct CUIDef : CIVDeletable, CIVRefCount {
 unsigned char DefinitionData[0x221 - 8]; bool PCStyle;
 void Release() { DecRef(); if (GetRefCount() == 0) DeleteSelf(); }
};
// CDefPointer<CUIDef> returned by value (hidden pointer) from CComponent::LoadAndReturnDef.
struct CUIDefPointer {
 CUIDef* Object;
 FABLE_FORCEINLINE ~CUIDefPointer() { if (Object) { Object->Release(); Object = 0; } }
 CUIDef* operator->() const { return Object; }
};
namespace NUISystem {

// Local models: rebuild/include/engine/CObserver.h / CHoverable.h are flattened PODs (`void* __vftable`)
// that cannot carry the virtual dispatch these bodies make, and CComponent is quarantined.
class CComponent;
struct CComponentPointer { CComponent* Data; void* Info; };   // CCountedPointer<NUISystem::CComponent>
struct CActionList;                  // std::list<CCountedPointer<CAction>>
// CObserver: secondary base at +4 (vtable 0x01249530 for CFrontEndButton): slot 1 ProcessEvent,
// slot 3 ObserveEvent, slot 4 IgnoreEvent; EventsToObserve set + PreventObservation.
// CRedefinerList (a CList; GetType() == 8): CList's own slots continue the vtable from 142.
class CRedefinerList : public CComponent { public:
 virtual void Slot142()=0; virtual void Slot143()=0; virtual void Slot144()=0; virtual void Slot145()=0; virtual void Slot146()=0; virtual void Slot147()=0;
 virtual void Slot148()=0; virtual void Slot149()=0; virtual void Slot150()=0; virtual void Slot151()=0; virtual void Slot152()=0; virtual void Slot153()=0;
 virtual void Slot154()=0; virtual void Slot155()=0; virtual void Slot156()=0; virtual void Slot157()=0; virtual void Slot158()=0; virtual void Slot159()=0;
 virtual void Slot160()=0; virtual void Slot161()=0; virtual void Slot162()=0; virtual void Slot163()=0; virtual void Slot164()=0; virtual void Slot165()=0;
 virtual void Slot166()=0; virtual void Slot167()=0; virtual void Slot168()=0;
 virtual bool AreThereAnyDeletions(); // slot 169 (+0x2a4)
 virtual void Slot170()=0; virtual void Slot171()=0; virtual void Slot172()=0;
 virtual void ScrollUntilChild(CComponent*); // slot 173 (+0x2b4)
};
// CMenuEntry (vtable 0x0124662C). Retail offsets.
class CMenuEntry : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CMenuEntry();
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void Update(float);
    virtual void AddChildDynamically(CCountedPointer<NUISystem::CComponent> &);
    virtual void AddChild(CCountedPointer<NUISystem::CComponent> &);
    virtual void RemoveChild(unsigned long);
    virtual void AddThingActionParam(long);
    virtual void AddUIActionParam(NUISystem::CActionParam *);
    virtual void MakeUnavailable();
    virtual void MakeUnavailableDynamically();
    virtual void MakeAvailable();
    virtual void MakeAvailableDynamically();
    virtual void AddAction(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnSelected(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnUnselected(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnBack(CCountedPointer<NUISystem::CAction> &);
    virtual void AddPreAction(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnVisible(CCountedPointer<NUISystem::CAction> &);
    virtual bool IsClickable() const;
    virtual void OnLeftClicked();
    virtual void OnLeftUnclicked();
    virtual void OnRightClicked();
    virtual void OnRightUnclicked();
    virtual std::list<CCountedPointer<NUISystem::CAction>,std::allocator<CCountedPointer<NUISystem::CAction> > > *GetActions();
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void OnObserverRemove();
    virtual void GoForward();
    virtual void GoBackwards();
 public:
 unsigned char _pad18[0x30 - 0x18];
 float CurrentTime;                   // +0x30
 unsigned char _pad34[0xc8 - 0x34];
 CComponent* Parent;                  // +0xc8
 unsigned char _padcc[0x160 - 0xcc];
 bool WasHovered;                     // +0x160 CHoverable::WasHovered
 unsigned char _pad161[0x17c - 0x161];
 CActionList* PActionsOnLeftUnclicked; // +0x17c
 unsigned char _pad180[0x188 - 0x180];
 CActionList* PActionsOnRightClicked;  // +0x188
 unsigned char _pad18c[0x194 - 0x18c];
 float LastEventTime;                 // +0x194
 
};
void CMenuEntry::AddChildDynamically(CCountedPointer<NUISystem::CComponent> & child)
{
 child.Data->GetType();
 CClickable::AddChildDynamically(child);
}
}