// Links the row object: CAIStateGroup_GoToPub::PayAtBar: find the pay point, walk there, pay; the first step that fails ends the state group.
#include <stdio.h>
#include <string.h>
class C3DVector; class CRightHandedSet;
class CAIStateGroupBase { public: void Terminate(); };
class CAIStateGroup_GoToPub : public CAIStateGroupBase { protected: bool GetPayPoint(); bool WalkToPoint(const C3DVector& pos, const CRightHandedSet& rhset); bool PayMoney(); bool PayAtBar(); };
struct Run : CAIStateGroup_GoToPub { bool Go() { return PayAtBar(); } };
static unsigned long g_self[64]; static bool g_point, g_walk, g_money; static int g_steps, g_ended, g_bad;
void CAIStateGroupBase::Terminate() { if ((void*)this != g_self) ++g_bad; ++g_ended; }
bool CAIStateGroup_GoToPub::GetPayPoint() { if ((void*)this != g_self) ++g_bad; g_steps = g_steps * 10 + 1; return g_point; }
bool CAIStateGroup_GoToPub::WalkToPoint(const C3DVector& pos, const CRightHandedSet& rhset)
{
    if ((void*)this != g_self || (char*)&pos != (char*)g_self + 0x78 || (char*)&rhset != (char*)g_self + 0x84) ++g_bad;
    g_steps = g_steps * 10 + 2; return g_walk;
}
bool CAIStateGroup_GoToPub::PayMoney() { if ((void*)this != g_self) ++g_bad; g_steps = g_steps * 10 + 3; return g_money; }
#define CHECK(x) if (!(x)) { printf("0094aac0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Run* run = (Run*)g_self;
    g_point = g_walk = g_money = true;
    CHECK(run->Go() && g_steps == 123 && g_ended == 0)
    g_steps = 0; g_money = false; CHECK(!run->Go() && g_steps == 123 && g_ended == 1)
    g_steps = 0; g_walk = false; CHECK(!run->Go() && g_steps == 12 && g_ended == 2)
    g_steps = 0; g_point = false; CHECK(!run->Go() && g_steps == 1 && g_ended == 3)
    CHECK(g_bad == 0)
    printf("0094aac0_TEST PASS\n");
    return 0;
}
