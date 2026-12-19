// Behaviour test for 0x0054D170 CFrontEndList::AddScrollingChildAndSetOffsets: model plus the row's body, the component and
// its state map stubbed. Checks: all six states get the next position; the alpha byte in all six is 0 below 0, 255 above 1,
// else alpha * 255 truncated; the next alpha drops by AlphaOffset and the next position moves by PositionOffset; AddChild gets
// the child once and the scrolling children gain its pointer.
#include <stdio.h>
#include <map>
#include <vector>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
struct C2DVector { float X, Y; };
struct CRGBColour { unsigned char B, G, R, A; };
struct CUIState { C2DVector Position; CRGBColour Colour; };
struct CComponent {
    std::map<unsigned long, CUIState> States; int Adds;
    CComponent() : Adds(0) {}
    std::map<unsigned long, CUIState>& GetStates() { return States; }
    void AddChild(struct CCP& c);
};
struct CCP { CComponent* Data; CComponent* operator->() const { return Data; } CComponent* Get() const { return Data; } };
struct CFrontEndList : CComponent {
    std::vector<CComponent*> ScrollingChildren; C2DVector PositionOffset; float AlphaOffset;
    float NextScrollingChildAlpha; C2DVector NextScrollingChildPosition; CComponent* Added;
    void AddChild(CCP& c) { Added = c.Data; ++c.Data->Adds; }
    void AddScrollingChildAndSetOffsets(CCP& child);
};
void CFrontEndList::AddScrollingChildAndSetOffsets(CCP& child)
{
    for (unsigned long s = 0; s < 6; ++s) child->GetStates()[s].Position = NextScrollingChildPosition;
    if (NextScrollingChildAlpha < 0.0f) { for (unsigned long s = 0; s < 6; ++s) child->GetStates()[s].Colour.A = 0; }
    else if (NextScrollingChildAlpha > 1.0f) { for (unsigned long s = 0; s < 6; ++s) child->GetStates()[s].Colour.A = 0xff; }
    else { for (unsigned long s = 0; s < 6; ++s) child->GetStates()[s].Colour.A = (unsigned char)(NextScrollingChildAlpha * 255.0f); }
    NextScrollingChildAlpha -= AlphaOffset;
    NextScrollingChildPosition.X += PositionOffset.X;
    NextScrollingChildPosition.Y += PositionOffset.Y;
    AddChild(child);
    ScrollingChildren.push_back(child.Get());
}
static void Set(CFrontEndList& l, float a, float x, float y) { l.NextScrollingChildAlpha = a; l.NextScrollingChildPosition.X = x; l.NextScrollingChildPosition.Y = y;
    l.PositionOffset.X = 2.0f; l.PositionOffset.Y = 3.0f; l.AlphaOffset = 0.25f; l.Added = 0; l.ScrollingChildren.clear(); }
int main()
{
    CFrontEndList l;
    { CComponent c; CCP p = { &c }; Set(l, 0.5f, 10.0f, 20.0f); l.AddScrollingChildAndSetOffsets(p);
      bool ok = c.States.size() == 6; for (unsigned long s = 0; s < 6; ++s) ok = ok && c.States[s].Position.X == 10.0f && c.States[s].Position.Y == 20.0f && c.States[s].Colour.A == 127;
      CHECK(ok); CHECK(l.NextScrollingChildAlpha == 0.25f && l.NextScrollingChildPosition.X == 12.0f && l.NextScrollingChildPosition.Y == 23.0f);
      CHECK(l.Added == &c && c.Adds == 1 && l.ScrollingChildren.size() == 1 && l.ScrollingChildren[0] == &c); }
    { CComponent c; CCP p = { &c }; Set(l, -0.5f, 0, 0); l.AddScrollingChildAndSetOffsets(p);
      bool ok = true; for (unsigned long s = 0; s < 6; ++s) ok = ok && c.States[s].Colour.A == 0; CHECK(ok && l.NextScrollingChildAlpha == -0.75f); }
    { CComponent c; CCP p = { &c }; Set(l, 1.5f, 0, 0); l.AddScrollingChildAndSetOffsets(p);
      bool ok = true; for (unsigned long s = 0; s < 6; ++s) ok = ok && c.States[s].Colour.A == 0xff; CHECK(ok); }
    { CComponent c; CCP p = { &c }; Set(l, 1.0f, 0, 0); l.AddScrollingChildAndSetOffsets(p); CHECK(c.States[5].Colour.A == 255); }
    if (g_fail == 0) printf("0054d170_TEST PASS\n");
    return g_fail;
}
