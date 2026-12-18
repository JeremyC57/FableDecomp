// Behaviour test for 0x00548F40 CTextSlider::ChangeState: model plus the row's body (the manager, children, actions and
// accept button stubbed). Checks the up-front highlight of the selected child (only when in range); state 0 with and without a
// cancel (restore, actions get the start value, Move, reload, start = selection, base call); state 3 (observer added and the
// four events observed); state 5 (base call first, every child dimmed, then the selected child highlighted again, start and
// original selection, accept button faded to alpha 0x80 only when it is not observing mouse movement); default (observer
// removed); and the alpha byte forced to 0x80 when MaxChild is 0.
#include <stdio.h>
#include <vector>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
enum { UI_EVENT_SELECT = 4, UI_EVENT_BACK = 5, UI_EVENT_SLIDER_LEFT = 20, UI_EVENT_SLIDER_RIGHT = 21, UI_EVENT_MOUSE_MOVEMENT = 25 };
struct CRGBColour { unsigned char B, G, R, A; };
struct CChild { unsigned long State; int Calls; void ChangeState(unsigned long s) { State = s; ++Calls; } };
template <class T> struct CCountedPointer { T* Data; T* operator->() const { return Data; } };
struct CParam { long Value; };
struct CAction { std::vector<CParam*> UIActionParams; int Runs; };
struct CButton {
    bool Observing; CRGBColour C; float T;
    bool IsObservingEvent(long e) { return e == UI_EVENT_MOUSE_MOVEMENT && Observing; }
    CRGBColour GetColour() { return C; }
    void ChangeColour(const CRGBColour& c, float t, bool) { C = c; T = t; }
};
struct CManager {
    enum EChange { UI_CHANGE_ACCEPT = 0, UI_CHANGE_REJECT = 1 };
    long Change; void* Observer; int Removed;
    long GetChange() { return Change; }
    void AddObserver(void* o) { Observer = o; }
    void RemoveObserver(void*) { ++Removed; }
    void Action(CCountedPointer<CAction>& a) { ++a->Runs; }
    static CManager* GetInstance();
};
static CManager g_mgr;
CManager* CManager::GetInstance() { return &g_mgr; }
struct CChangingStateComponent { unsigned long BaseState; int BaseCalls; void ChangeState(unsigned long s) { BaseState = s; ++BaseCalls; } };
struct CTextSlider : CChangingStateComponent {
    std::vector<CCountedPointer<CChild> > Children; CRGBColour Colour;
    unsigned long SelectedChild, PreviouslySelectedChild, StartSelectedChild; bool Move;
    std::vector<CCountedPointer<CAction> > Actions;
    unsigned long OriginalSelectedChild; CButton* PAcceptButton; unsigned long MaxChild;
    int Reloads; long Observed[8]; int NObserved;
    void GetValueFromProfile() { ++Reloads; }
    void ObserveEvent(long e) { Observed[NObserved++] = e; }
    void ChangeState(unsigned long state);
};
void CTextSlider::ChangeState(unsigned long state)
{
    if (SelectedChild < Children.size())
        Children[SelectedChild]->ChangeState(3);
    switch (state) {
    case 0:
        if (CManager::GetInstance()->GetChange() == CManager::UI_CHANGE_REJECT) {
            PreviouslySelectedChild = SelectedChild;
            SelectedChild = StartSelectedChild;
            if (PreviouslySelectedChild != SelectedChild) {
                for (unsigned long i = 0; i < Actions.size(); ++i) {
                    static_cast<CParam*>(Actions[i]->UIActionParams.front())->Value = SelectedChild;
                    CManager::GetInstance()->Action(Actions[i]);
                }
                Move = true;
            }
        }
        GetValueFromProfile();
        StartSelectedChild = SelectedChild;
        CChangingStateComponent::ChangeState(state);
        break;
    case 3:
        CManager::GetInstance()->AddObserver(this);
        ObserveEvent(UI_EVENT_SELECT);
        ObserveEvent(UI_EVENT_BACK);
        ObserveEvent(UI_EVENT_SLIDER_LEFT);
        ObserveEvent(UI_EVENT_SLIDER_RIGHT);
        CChangingStateComponent::ChangeState(state);
        break;
    case 5:
        CChangingStateComponent::ChangeState(state);
        for (unsigned long i = 0; i < Children.size(); ++i)
            Children[i]->ChangeState(1);
        GetValueFromProfile();
        StartSelectedChild = SelectedChild;
        OriginalSelectedChild = SelectedChild;
        if (PAcceptButton && !PAcceptButton->IsObservingEvent(UI_EVENT_MOUSE_MOVEMENT)) {
            CRGBColour colour = PAcceptButton->GetColour();
            colour.A = 0x80;
            PAcceptButton->ChangeColour(colour, 0.2f, false);
        }
        if (SelectedChild < Children.size())
            Children[SelectedChild]->ChangeState(3);
        break;
    default:
        CManager::GetInstance()->RemoveObserver(this);
        CChangingStateComponent::ChangeState(state);
        break;
    }
    if (MaxChild == 0)
        Colour.A = 0x80;
}
static CChild kids[3]; static CParam prm[2]; static CAction act[2]; static CButton btn;
static void Reset(CTextSlider& s)
{
    s.Children.clear(); s.Actions.clear();
    for (int i = 0; i < 3; ++i) { kids[i].State = 99; kids[i].Calls = 0; CCountedPointer<CChild> p = { &kids[i] }; s.Children.push_back(p); }
    for (int i = 0; i < 2; ++i) { prm[i].Value = -1; act[i].UIActionParams.clear(); act[i].UIActionParams.push_back(&prm[i]); act[i].Runs = 0;
        CCountedPointer<CAction> p = { &act[i] }; s.Actions.push_back(p); }
    s.BaseState = 77; s.BaseCalls = 0; s.Colour.A = 0xff; s.SelectedChild = 1; s.PreviouslySelectedChild = 0; s.StartSelectedChild = 2;
    s.Move = false; s.OriginalSelectedChild = 9; btn.Observing = false; btn.C.A = 0x10; btn.T = 0; s.PAcceptButton = &btn; s.MaxChild = 2;
    s.Reloads = 0; s.NObserved = 0; g_mgr.Change = 0; g_mgr.Observer = 0; g_mgr.Removed = 0;
}
int main()
{
    CTextSlider s;
    // state 0, no cancel
    Reset(s); s.ChangeState(0);
    CHECK(kids[1].State == 3 && kids[1].Calls == 1 && kids[0].Calls == 0);
    CHECK(s.SelectedChild == 1 && s.StartSelectedChild == 1 && !s.Move && act[0].Runs == 0 && s.Reloads == 1);
    CHECK(s.BaseState == 0 && s.BaseCalls == 1 && s.Colour.A == 0xff);
    // state 0, cancel with a moved selection
    Reset(s); g_mgr.Change = 1; s.ChangeState(0);
    CHECK(s.PreviouslySelectedChild == 1 && s.SelectedChild == 2 && s.StartSelectedChild == 2 && s.Move);
    CHECK(prm[0].Value == 2 && prm[1].Value == 2 && act[0].Runs == 1 && act[1].Runs == 1 && s.BaseCalls == 1);
    // state 0, cancel without a move
    Reset(s); g_mgr.Change = 1; s.StartSelectedChild = 1; s.ChangeState(0);
    CHECK(!s.Move && act[0].Runs == 0 && s.PreviouslySelectedChild == 1);
    // state 3
    Reset(s); s.ChangeState(3);
    CHECK(g_mgr.Observer == &s && s.NObserved == 4 && s.Observed[0] == 4 && s.Observed[1] == 5 && s.Observed[2] == 20 && s.Observed[3] == 21);
    CHECK(s.BaseState == 3 && s.BaseCalls == 1);
    // state 5
    Reset(s); s.ChangeState(5);
    CHECK(s.BaseState == 5 && s.BaseCalls == 1 && kids[0].State == 1 && kids[2].State == 1 && kids[1].State == 3 && kids[1].Calls == 3);
    CHECK(s.StartSelectedChild == 1 && s.OriginalSelectedChild == 1 && s.Reloads == 1 && btn.C.A == 0x80 && btn.T == 0.2f);
    Reset(s); btn.Observing = true; s.ChangeState(5);
    CHECK(btn.C.A == 0x10 && btn.T == 0);
    Reset(s); s.PAcceptButton = 0; s.SelectedChild = 7; s.ChangeState(5);
    CHECK(kids[0].Calls == 1 && kids[1].Calls == 1 && kids[2].Calls == 1 && s.OriginalSelectedChild == 7);
    // default
    Reset(s); s.ChangeState(6);
    CHECK(g_mgr.Removed == 1 && s.BaseState == 6 && s.BaseCalls == 1);
    // empty slider
    Reset(s); s.MaxChild = 0; s.ChangeState(6);
    CHECK(s.Colour.A == 0x80);
    if (g_fail == 0) printf("00548f40_TEST PASS\n");
    return g_fail;
}
