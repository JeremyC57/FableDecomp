// NUISystem::CListArrow::ChangeState(unsigned long state) -- only while the arrow is armed (byte +0x18c): the CChangingStateComponent base changes state (0x0052CF40) and the arrow is disarmed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054C270, length 48 bytes.
// Leaf: ?ChangeState@CListArrow@NUISystem@@UAEXK@Z
// Callees: CChangingStateComponent::ChangeState @ 0x0052CF40. Shape: `this` in esi (ecx still holds it for the base call), `ret 4`.
// Naming (NF481 gen): 0x0052CF40 ?ChangeState@CChangingStateComponent@NUISystem@@UAEXK@Z (was ?ChangeState@CChangingStateComponent_0054c270@@QAEXJ@Z, MEMBER)
namespace NUISystem { class CChangingStateComponent { public: virtual void ChangeState(unsigned long); }; }  // NF481: PDB declaration (bodiless, r3)
// P4A_R11B2: the self is the virtual override of vftable 0x01248F94 slot 48 (Ego_r + FableWin: virtual public, unsigned long);
// the local base becomes polymorphic (its vptr is retail's slot table at +0, the pad shrinks by 4) so +0x18c is unchanged.
struct CChangingStateComponent_0054c270 {
    virtual ~CChangingStateComponent_0054c270();
    unsigned char _pad04[0x188];
};

namespace NUISystem {
class CListArrow : public CChangingStateComponent_0054c270 { public:
    bool m_armed;                                  // +0x18c
    virtual void ChangeState(unsigned long state);
};
}

void NUISystem::CListArrow::ChangeState(unsigned long state)
{
    if (m_armed) {
        reinterpret_cast<NUISystem::CChangingStateComponent*>(this)->NUISystem::CChangingStateComponent::ChangeState(state);
        m_armed = false;
    }
}