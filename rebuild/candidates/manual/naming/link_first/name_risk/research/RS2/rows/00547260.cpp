// NUISystem::CScrollingComponent::`scalar deleting destructor'(unsigned int flags) -- run the (empty) CScrollingComponent destructor and free the control when bit 0 is set
// Leaf: ??_GCScrollingComponent@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00547260, 50 bytes, thiscall, `ret 4`.
// Identity (proven): it stores CScrollingComponent's three vtables 0x012482CC / 0x012482A8 / 0x012482A0 (RTTI .?AVCScrollingComponent@NUISystem@@; the
//   CUIInterface, CObserver and CActionParam sub-objects at +0, +4, +0x18) and calls NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0; it
//   is slot 0 of the primary vtable and the target of the two this-adjusting thunks just before it.
// Callees: NUISystem::CChangingStateComponent::~CChangingStateComponent() 0x0052CCF0, operator delete 0x00BFE9BC.
// Shape (family M126, representative 0x00546F00): the compiler-generated virtual `??_G` with CScrollingComponent's empty inline destructor
//   (the three vptr stores, then the base destructor); MakeOne's `new` emits the vtable and with it this function (not part
//   of the retail body).
// Header debt: the NUISystem control hierarchy is modelled by its three polymorphic bases and the base class's retail size.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
void* __cdecl operator new(unsigned int size);
void __cdecl operator delete(void* p);                      // 0x00BFE9BC
namespace NUISystem {
class CScrollingComponent : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CScrollingComponent() { }
    virtual void Initialise();
    virtual void Update(float);
    virtual void ChangeState(unsigned long);
    virtual void UpdatePosition(float);

public:
    CScrollingComponent(long a0) : CChangingStateComponent(a0) { }
};
}
NUISystem::CScrollingComponent* MakeOne(long a0)   // emits the vtable (and the scalar deleting destructor); not part of the retail body
{
    return new NUISystem::CScrollingComponent(a0);
}