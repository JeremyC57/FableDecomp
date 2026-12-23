// NUISystem::CHoverable::CHoverable(long owner) -- the CChangingStateComponent base (0x0052CC50), the three vtables (0x0124BFB4 / 0x0124BF90 / 0x0124BF88), the members at +0x15c..+0x168 cleared, then the front-end manager (GetInstance @ 0x0041E5F2, `__fastcall`) registers this component's first interface (+4) through its virtual slot 2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055BA20, length 96 bytes.
// Shape: the interface address in edi before the vtable stores, `mov eax,esi`, `ret 4`.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
class C2DBoxI; class C2DVector; template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
namespace NUISystem {
class CObserver;
class CManager { public:
    virtual void v000(); virtual void v001();
    virtual void RegisterHoverable(CObserver* component);   // slot 2 (+0x08)
    static CManager* __fastcall GetInstance();   // 0x0041E5F2
};
class CHoverable : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CHoverable();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddActionOnHovered(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnUnhovered(CCountedPointer<NUISystem::CAction> &);
    virtual void IgnoreEvent(NUISystem::EEvent);
    virtual void ChangePosition(const C2DVector &, float, bool);
    virtual void RemoveFromHoveredList();
protected:
    virtual bool IsHovered(C2DBoxI &) const;
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void UpdateHovering();
    virtual void OnDeactivate();
 public:      // vtables 0x0124BFB4 / 0x0124BF90 / 0x0124BF88
    long  m_15c;                                   // +0x15c
    bool  m_160;                                   // +0x160
    long  m_164;                                   // +0x164
    long  m_168;                                   // +0x168
    CHoverable(long owner);
};

CHoverable::CHoverable(long owner)
    : CChangingStateComponent(owner), m_15c(0), m_160(false), m_164(0), m_168(0)
{
    CManager::GetInstance()->RegisterHoverable(this);
}
}