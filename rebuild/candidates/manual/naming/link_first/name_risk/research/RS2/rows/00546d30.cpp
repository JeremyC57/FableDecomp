// NUISystem::CTextContainer::CTextContainer(long owner) -- CChangingStateComponent(owner), the three vtables of this class, then GetDataFromDef() fills Window from the def
// Leaf: ??0CTextContainer
// Retail: Fable.exe @ 0x00546D30, 46 bytes (+ int3 padding). Vtables 0x01248064 / 0x0124803C / 0x01248034 are
// NUISystem::CTextContainer (rtti-vtables.tsv).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50 (manifest "CDraggableInto"),
// NUISystem::CTextContainer::GetDataFromDef @ 0x00546CD0 (on `this`, in the body).
// Shape: the landed CZoomingComponent constructor (0x00546B00) without member initialisers: base call, `mov ecx,esi`,
// the three vtable stores (+0, +4, +0x18), the body call. Bases modelled as in that constructor.
// Retail layout = Ego_r.pdb minus 0x30 (Window +0x15C; retail CChangingStateComponent 0x15C bytes, PDB 0x18C).
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; }
namespace NUISystem {




struct C2DBoxF {
    float TLX, TLY, BRX, BRY;
};


class CTextContainer : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTextContainer();
    virtual void Initialise();
    virtual void AddChild(CCountedPointer<NUISystem::CComponent> &);
 public:  // vtables 0x01248064 / 0x0124803C / 0x01248034
    C2DBoxF Window;                                // +0x15C
    CTextContainer(long owner);
    void GetDataFromDef();                         // 0x00546CD0
};

CTextContainer::CTextContainer(long owner)
    : CChangingStateComponent(owner)
{
    GetDataFromDef();
}

}