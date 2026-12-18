// Behaviour test for 0x005453D0: model plus the body verbatim from the row, the component and its state map stubbed.
// Checks the state-0 position copy, the alpha byte (below 0 -> 0, above 1 -> 255, else alpha * 255 truncated), the Y step,
// the normal step (alpha and X advance), the bounce at alpha 1 (both offsets negated, then either X = 0 / alpha = 1 when the
// current alpha is below 1, or the negated step applied), and that AddChild gets the same child every time.
#include <stdio.h>
#include <map>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
struct C2DVector { float X, Y; };
struct CRGBColour { unsigned char B, G, R, A; };
struct CUIState { C2DVector Position; CRGBColour Colour; };
struct CComponent {
    std::map<unsigned long, CUIState> States; int Adds;
    CComponent() : Adds(0) {}
    std::map<unsigned long, CUIState>& GetStates() { return States; }
};
template <class T> struct CCountedPointer { T* Data; T* operator->() const { return Data; } };
struct CSpellContainerList {
    float NextSpellContainerAlpha; C2DVector NextSpellContainerPosition; C2DVector PositionOffsetToUse; float AlphaOffsetToUse;
    CComponent* Added;
    void AddChild(CCountedPointer<CComponent>& c) { Added = c.Data; ++c.Data->Adds; }
    void AddChildAndSetOffsets(CCountedPointer<CComponent>& child);
};
void CSpellContainerList::AddChildAndSetOffsets(CCountedPointer<CComponent>& child)
{
    child->GetStates()[0].Position = NextSpellContainerPosition;
    if (NextSpellContainerAlpha < 0.0f)
        child->GetStates()[0].Colour.A = 0;
    else if (NextSpellContainerAlpha > 1.0f)
        child->GetStates()[0].Colour.A = 0xff;
    else
        child->GetStates()[0].Colour.A = (unsigned char)(NextSpellContainerAlpha * 255.0f);
    NextSpellContainerPosition.Y += PositionOffsetToUse.Y;
    float alpha = NextSpellContainerAlpha + AlphaOffsetToUse;
    if (alpha >= 1.0f) alpha = 1.0f;
    if (!(alpha >= 1.0f)) {
        NextSpellContainerAlpha = alpha;
        NextSpellContainerPosition.X += PositionOffsetToUse.X;
    } else {
        AlphaOffsetToUse = -AlphaOffsetToUse;
        PositionOffsetToUse.X = -PositionOffsetToUse.X;
        if (NextSpellContainerAlpha < 1.0f) {
            NextSpellContainerPosition.X = 0.0f;
            NextSpellContainerAlpha = 1.0f;
        } else {
            NextSpellContainerPosition.X += PositionOffsetToUse.X;
            NextSpellContainerAlpha += AlphaOffsetToUse;
        }
    }
    AddChild(child);
}
static void Set(CSpellContainerList& s, float a, float x, float y, float ox, float oy, float oa)
{ s.NextSpellContainerAlpha = a; s.NextSpellContainerPosition.X = x; s.NextSpellContainerPosition.Y = y;
  s.PositionOffsetToUse.X = ox; s.PositionOffsetToUse.Y = oy; s.AlphaOffsetToUse = oa; s.Added = 0; }
int main()
{
    CSpellContainerList s; CComponent c; CCountedPointer<CComponent> p = { &c };
    Set(s, 0.5f, 10.0f, 20.0f, 2.0f, 3.0f, 0.25f); s.AddChildAndSetOffsets(p);
    CHECK(c.States[0].Position.X == 10.0f && c.States[0].Position.Y == 20.0f && c.States[0].Colour.A == 127);
    CHECK(s.NextSpellContainerAlpha == 0.75f && s.NextSpellContainerPosition.X == 12.0f && s.NextSpellContainerPosition.Y == 23.0f);
    CHECK(s.Added == &c && c.Adds == 1 && s.AlphaOffsetToUse == 0.25f);
    Set(s, -0.5f, 0, 0, 1, 1, 0.25f); s.AddChildAndSetOffsets(p); CHECK(c.States[0].Colour.A == 0 && s.NextSpellContainerAlpha == -0.25f);
    Set(s, 0.9f, 5.0f, 0, 2.0f, 1, 0.25f); s.AddChildAndSetOffsets(p);   // 0.9 + 0.25 reaches 1: bounce, current below 1
    CHECK(s.AlphaOffsetToUse == -0.25f && s.PositionOffsetToUse.X == -2.0f && s.NextSpellContainerPosition.X == 0.0f && s.NextSpellContainerAlpha == 1.0f);
    s.AddChildAndSetOffsets(p);                                             // from alpha 1 with the negated offset: normal step down
    CHECK(c.States[0].Colour.A == 255 && s.NextSpellContainerAlpha == 0.75f && s.NextSpellContainerPosition.X == -2.0f);
    Set(s, 1.5f, 5.0f, 0, 2.0f, 1, 0.25f); s.AddChildAndSetOffsets(p);   // above 1: 255, bounce, current not below 1
    CHECK(c.States[0].Colour.A == 255 && s.NextSpellContainerPosition.X == 3.0f && s.NextSpellContainerAlpha == 1.25f && c.Adds == 5);
    puts(g_fail ? "005453d0_TEST FAIL" : "005453d0_TEST PASS");
    return g_fail ? 1 : 0;
}
