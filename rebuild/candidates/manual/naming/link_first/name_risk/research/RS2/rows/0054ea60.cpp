// NUISystem::CViewport::CViewport(const CViewport& other) -- copy constructor: copy the changing-state component base, then start a fresh viewport (empty primitive handle, no fake children, graphic index 0) and reload its data from the def
// Leaf: ??0CViewport@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x0054EA60, 96 bytes, thiscall `ret 4`.
// Identity (proven): stores CViewport's three vtables 0x01249A5C / 0x01249A38 / 0x01249A30 (RTTI NUISystem::CViewport)
// after calling CChangingStateComponent's copy constructor 0x0052CCA0; Ego_r.pdb holds exactly two CViewport
// constructors, (long) = 0x0054EA00 (landed; same body over CChangingStateComponent(long) 0x0052CC50) and this
// ??0CViewport@NUISystem@@QAE@ABV01@@Z. Same shape as the landed CSprite copy constructor 0x0041B870.
// Callees: CChangingStateComponent(const CChangingStateComponent&) 0x0052CCA0, CBaseClass::CBaseClass() 0x0099A2D0
// (the handle's root), CViewport::GetDataFromDef() 0x0054E5D0 (Ego_r.pdb ?GetDataFromDef@CViewport@NUISystem@@QAEXXZ;
// landed at that address under that name).
// Shape: the base copy, the three vptrs, then the members in declaration order: Handle (inline CEnginePrimitiveHandle():
// root ctor on `lea edi,[esi+15Ch]`, vtable 0x0122F598, Data = 0), the empty STLport FakeChildren vector, GraphicIndex = 0,
// then GetDataFromDef().
// Layout: retail CChangingStateComponent is 0x15C bytes (RTTI bases CUIInterface @0, CObserver @4, CActionParam @0x18);
// CViewport members at Ego_r.pdb offset - 0x30: Handle +0x15C, FakeChildren +0x164 (STLport vector, 12 bytes),
// GraphicIndex +0x170. No engine header for CViewport (local polymorphic partial view as the landed CSprite rows).
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
class CIVCountedPointeeBase;
class CEnginePersistentPrimitiveBase;

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/NUISystem_CChangingStateComponent.h"
class C2DVector; class CEnginePrimitiveHandle; class CIEngine;
namespace NUISystem { class CComponent; }

template <class T> class CIVCountedPointer {
public:
    CIVCountedPointeeBase* Object;                          // +0x00 (Ego_r.pdb)
    CIVCountedPointer() : Object(0) { }
};

class CEnginePrimitiveHandle : public CBaseClass {          // vtable 0x0122F598
public:
    CIVCountedPointer<CEnginePersistentPrimitiveBase> Data; // +0x04
    CEnginePrimitiveHandle() { }
    virtual ~CEnginePrimitiveHandle();
};

#include "stlport/fable_containers.h"
namespace NUISystem {
class CViewport : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CViewport();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual C2DVector GetSize() const;
    virtual C2DVector GetDynamicSize() const;
    virtual void Initialise();
    virtual void AddFakeChild(NUISystem::CComponent *);
    virtual void FakeChildDying(NUISystem::CComponent *);
    virtual void ClearHandle();

public:
    CEnginePrimitiveHandle Handle;                          // +0x15C
    std::vector<CComponent*> FakeChildren;                  // +0x164
    unsigned long GraphicIndex;                             // +0x170
    CViewport(const CViewport& other);
    void GetDataFromDef();                                  // 0x0054E5D0
};

CViewport::CViewport(const CViewport& other)
    : CChangingStateComponent(other),
      GraphicIndex(0)
{
    GetDataFromDef();
}
}