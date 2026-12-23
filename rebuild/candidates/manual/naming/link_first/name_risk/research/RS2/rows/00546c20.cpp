// NUISystem::CZoomingComponent::`scalar deleting destructor'(unsigned int flags) -- runs ~CZoomingComponent (inlined) and frees the object when bit 0 of flags is set
// Leaf: ??_GCZoomingComponent@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00546C20, 69 bytes, `ret 4`. NUISystem::CZoomingComponent vtable 0x01247DC4 slot 0
//   (RTTI); the two thunks 0x00546C00 / 0x00546C10 (vtables 0x01247DA0 / 0x01247D98) adjust `this` and jump here.
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2, CObservable slot 5 (+0x14, RemoveObserver), ~CChangingStateComponent
//   0x0052CCF0, operator delete 0x00BFE9BC.
// Shape: VC7.1 expands the user destructor ~CZoomingComponent (defined out of line in this file, 0x00546660) inside the
//   compiler-generated ??_G: the three vtable stores, the RemoveObserver call, the base destructor call, then
//   `test byte ptr [esp+0Ch],1` and `operator delete(this)`; `this` is returned in eax.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
class C2DVector;
namespace NUISystem { enum EEvent; }
namespace NUISystem {



class CObserver;

class CObservable {                             // NUISystem::CManager's base (vtable 0x01230134)
public:
    virtual ~CObservable();                     // slot 0
    virtual void SetOwnedEvent(CObserver* observer, EEvent event);   // slot 1
    virtual void AddObserver(CObserver* observer);                   // slot 2
    virtual void _v3();
    virtual void _v4();
    virtual void RemoveObserver(CObserver* observer);                // slot 5 (+0x14)
};

class CManager : public CObservable {           // the front-end UI manager singleton (0xD0 bytes)
public:
    static CManager* __fastcall GetInstance();  // 0x0041E5F2
};




} // namespace NUISystem

namespace NUISystem {

class CZoomingComponent : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CZoomingComponent();
    virtual void Pan(C2DVector);
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void SetMinZoom(C2DVector &);
    virtual void SetMaxZoom(C2DVector &);
    virtual void SetZoomCenter(C2DVector &);
    virtual C2DVector GetZoomCenter();
    virtual void Update(float);

public:
};

CZoomingComponent::~CZoomingComponent()
{
    CManager::GetInstance()->RemoveObserver(this);
}

} // namespace NUISystem