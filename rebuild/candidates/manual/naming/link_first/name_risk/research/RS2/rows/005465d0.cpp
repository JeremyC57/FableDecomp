// NUISystem::CComponentContainer::`scalar deleting destructor'(unsigned int flags) -- run the (empty) CComponentContainer destructor and free the control when bit 0 is set
// Leaf: ??_GCComponentContainer@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005465D0, 50 bytes, thiscall, `ret 4`.
// Identity (proven): it stores CComponentContainer's three vtables 0x01247AF4 / 0x01247ACC / 0x01247AC4 (RTTI .?AVCComponentContainer@NUISystem@@; the
//   CUIInterface, CObserver and CActionParam sub-objects at +0, +4, +0x18) and calls NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0; it
//   is slot 0 of the primary vtable and the target of the two this-adjusting thunks just before it.
// Callees: NUISystem::CChangingStateComponent::~CChangingStateComponent() 0x0052CCF0, operator delete 0x00BFE9BC.
// Shape (family M125, representative 0x005465D0): the compiler-generated virtual `??_G` with CComponentContainer's empty inline destructor
//   (the three vptr stores, then the base destructor); MakeOne's `new` emits the vtable and with it this function (not part
//   of the retail body).
// Header debt: the NUISystem control hierarchy is modelled by its three polymorphic bases and the base class's retail size.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
class CCharString; class CRGBColour; class CWideString;
void* __cdecl operator new(unsigned int size);
void __cdecl operator delete(void* p);                      // 0x00BFE9BC
namespace NUISystem {
class CComponentContainer : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CComponentContainer() { }
    virtual void Initialise();
    virtual void AddTextLine(const CWideString &, CRGBColour, unsigned long, long);
    virtual void AddTextLine(const CWideString &, CRGBColour, CCharString, long);

public:
    CComponentContainer(long a0) : CChangingStateComponent(a0) { }
};
}
NUISystem::CComponentContainer* MakeOne(long a0)   // emits the vtable (and the scalar deleting destructor); not part of the retail body
{
    return new NUISystem::CComponentContainer(a0);
}