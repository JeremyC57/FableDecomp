// NUISystem::CDynamicList::CDynamicList(long) -- CChangingStateComponent(def) base, the three vtables, the list state and the scrolling-children vector cleared, then GetDataFromDef()
// Leaf: ??0CDynamicList@NUISystem@@QAE@J@Z
// Retail: Fable.exe @ 0x005415F0, 90 bytes, thiscall `ret 4`, returns this.
// Identity: the stored vtables 0x01246E44 / 0x01246E20 / 0x01246E18 are RTTI .?AVCDynamicList@NUISystem@@ (bases
// CChangingStateComponent -> CComponent, CObserver at +4, CActionParam at +0x18); PDB `??0CDynamicList@NUISystem@@QAE@J@Z`;
// caller CManager::CreateComponent(long) 0x0041D783.
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) 0x0052CC50 (`??0CChangingStateComponent@NUISystem@@QAE@J@Z`);
// CDynamicList::GetDataFromDef() 0x00541390 (PDB `?GetDataFromDef@CDynamicList@NUISystem@@IAEXXZ`, protected).
// Layout: Ego_r.pdb CDynamicList minus 0x30 (retail CChangingStateComponent is 0x15C bytes): BInitialised +0x15C,
// PositionOffset +0x160 (left to GetDataFromDef), TopIndex +0x168, SelectionIndex +0x16C, NumVisible +0x170,
// ScrollingChildren vector<CComponent*> +0x174. Bases as RTTI .?AVCDynamicList@NUISystem@@ lists them
// (CChangingStateComponent -> CComponent -> CUIInterface @0, CObserver @4, CActionParam @0x18).
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CChangingStateComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; enum EEvent; }
namespace NUISystem {
struct C2DVector {
    float X, Y;
};
class CDynamicList : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDynamicList();
    virtual void Update(float);
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void ResetPositions();
    virtual unsigned long GetSelectedIndex();
    virtual void SetSelectionIndex(unsigned long);
    virtual void ScrollSelectionUp();
    virtual void ScrollSelectionDown();
    virtual void RemoveChild(unsigned long);
    virtual void InsertChild(unsigned long, CCountedPointer<NUISystem::CComponent> &);
    virtual void DeleteChild(unsigned long);
    virtual std::vector<NUISystem::CComponent *,std::allocator<NUISystem::CComponent *> > &GetScrollingChildren();
 public:    // vtables 0x01246E44 / 0x01246E20 / 0x01246E18
    CDynamicList(long definition);
    long                      BInitialised;      // +0x15C
    C2DVector                 PositionOffset;    // +0x160
    long                      TopIndex;          // +0x168
    long                      SelectionIndex;    // +0x16C
    long                      NumVisible;        // +0x170
    std::vector<CComponent*>  ScrollingChildren; // +0x174
protected:
    void GetDataFromDef();                       // 0x00541390
};
CDynamicList::CDynamicList(long definition)
    : CChangingStateComponent(definition)
    , BInitialised(0)
    , TopIndex(0)
    , SelectionIndex(0)
    , NumVisible(0)
{
    GetDataFromDef();
}
}