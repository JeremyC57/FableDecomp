// Behaviour test for 0x0052C7E0 NUISystem::CChangingStateComponent::Update(float): a copy of the row logic over a stub component (DEF22: members
// renamed to the shared header ParentColour / ParentPosition / ParentZoom, CUIState::StateChangeFlag).
#include <cstdio>
struct CUIState { unsigned long StateChangeFlag; };   // engine/NUISystem_CUIState.h +0x00
class C2DVector { public: float X, Y; };
class CRGBColour { public: unsigned char B, G, R, A; };
static float g_baseDt = 0.0f; static int g_settled = 0;
struct CComponent {
    C2DVector ParentPosition, ParentZoom; CRGBColour ParentColour;
    virtual ~CComponent() { }
    virtual bool UpdateStates() = 0;
    virtual const CUIState* GetState(unsigned long state) = 0;
    virtual void OnStatesSettled() = 0;
    void Update(float dt) { g_baseDt = dt; }
};
struct CChangingStateComponent : CComponent {
    unsigned long TargetState; bool PreviousUpdateChanged;
    bool m_changed; CUIState m_state; bool m_hasState; unsigned long m_asked;
    virtual bool UpdateStates() { return m_changed; }
    virtual const CUIState* GetState(unsigned long s) { m_asked = s; return m_hasState ? &m_state : 0; }
    virtual void OnStatesSettled() { ++g_settled; }
    void Update(float deltaTime)
    {
        PreviousUpdateChanged = UpdateStates();
        const CUIState* state = GetState(TargetState);
        if (state) {
            if (state->StateChangeFlag & 0x10) { ParentColour.B = 0xff; ParentColour.G = 0xff; ParentColour.R = 0xff; ParentColour.A = 0xff; }
            if (state->StateChangeFlag & 0x20) { ParentPosition.Y = 0.0f; ParentPosition.X = 0.0f; }
            if (state->StateChangeFlag & 0x40) ParentZoom.X = ParentZoom.Y = 1.0f;
        }
        CComponent::Update(deltaTime);
        if (!PreviousUpdateChanged) OnStatesSettled();
    }
};
int main()
{
    CChangingStateComponent c;
    c.ParentPosition.X = 3; c.ParentPosition.Y = 4; c.ParentZoom.X = 2; c.ParentZoom.Y = 2;
    c.ParentColour.B = c.ParentColour.G = c.ParentColour.R = c.ParentColour.A = 0;
    c.TargetState = 7; c.m_changed = true; c.m_hasState = true; c.m_state.StateChangeFlag = 0x30;
    c.Update(0.25f);
    if (c.m_asked != 7 || !c.PreviousUpdateChanged || c.ParentColour.A != 0xff || c.ParentPosition.X != 0 ||
        c.ParentPosition.Y != 0 || c.ParentZoom.X != 2 || g_baseDt != 0.25f || g_settled != 0)
    { std::printf("0052c7e0_TEST FAIL\n"); return 1; }
    c.m_changed = false; c.m_state.StateChangeFlag = 0x40;
    c.Update(0.5f);
    if (c.ParentZoom.X != 1 || c.ParentZoom.Y != 1 || g_settled != 1) { std::printf("0052c7e0_TEST FAIL\n"); return 1; }
    c.m_hasState = false; c.ParentZoom.X = 5; c.Update(0.5f);
    if (c.ParentZoom.X != 5 || g_settled != 2) { std::printf("0052c7e0_TEST FAIL\n"); return 1; }
    std::printf("0052c7e0_TEST PASS\n");
    return 0;
}