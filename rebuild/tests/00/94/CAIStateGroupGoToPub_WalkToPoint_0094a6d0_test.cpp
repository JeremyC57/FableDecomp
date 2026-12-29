// Links the row object: CAIStateGroup_GoToPub::WalkToPoint: walk there, then look along the set; the bar point is given back when it does not come to an end.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void* table; CBaseObject* Item; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }

class C3DVector { public: float X, Y, Z; };
class CRightHandedSet;
class CThing;
class CThingPhysical { public: const C3DVector& PeekPos() const; };
enum EAIActionReturn { R0 }; enum EAIActionRepeat { A0 }; enum EMovementType { M0 };
class CAIStateGroupBase { protected:
    EAIActionReturn AIAction_MoveToPos(EAIActionRepeat repeat, C3DVector pos, bool& reached, EMovementType type, bool a, bool b, const CThing* thing, bool c, float d);
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat repeat, C3DVector pos, long flags, float precision); };
class CAIStateGroup_GoToPub : public CAIStateGroupBase { public: bool Run(const C3DVector& pos, const CRightHandedSet& set) { return WalkToPoint(pos, set); }
protected: bool WalkToPoint(const C3DVector& pos, const CRightHandedSet& set); void FreeBarPoint(); };
static int g_moves, g_looks, g_freed, g_wrong, g_moveMore, g_lookMore, g_moveEnd, g_lookEnd, g_killAt; static unsigned char* g_kill; static const void* g_group; static C3DVector g_here;
static void Step(const void* group) { if (group != g_group) ++g_wrong; if (g_moves + g_looks == g_killAt) *g_kill |= 1; }
const C3DVector& CThingPhysical::PeekPos() const { if (this != (void*)0x01230000) ++g_wrong; return g_here; }
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPos(EAIActionRepeat repeat, C3DVector pos, bool&, EMovementType type, bool a, bool b, const CThing* thing, bool c, float d)
{
    ++g_moves; Step(this);
    if (repeat != 2 || pos.X != 5.0f || pos.Y != 6.0f || pos.Z != 7.0f || type != 3 || !a || !b || thing || !c || d != 0.0f) ++g_wrong;
    return (EAIActionReturn)(g_moves <= g_moveMore ? 4 : g_moveEnd);
}
EAIActionReturn CAIStateGroupBase::AIAction_LookAtPos(EAIActionRepeat repeat, C3DVector pos, long flags, float precision)
{
    ++g_looks; Step(this);
    if (repeat != 2 || pos.X != 11.0f || pos.Y != 22.0f || pos.Z != 33.0f || flags != 0x11 || precision != 0.01f) ++g_wrong;
    return (EAIActionReturn)(g_looks <= g_lookMore ? 4 : g_lookEnd);
}
void CAIStateGroup_GoToPub::FreeBarPoint() { ++g_freed; if (this != g_group) ++g_wrong; }
static unsigned long g_pub[40], g_bar[40], g_words[32], g_brain[8]; static float g_set[9];
static bool Run(int moveMore, int moveEnd, int lookMore, int lookEnd, int killAt = -1, bool killBar = false)
{
    C3DVector pos = { 5.0f, 6.0f, 7.0f };
    g_moves = g_looks = g_freed = 0; g_moveMore = moveMore; g_moveEnd = moveEnd; g_lookMore = lookMore; g_lookEnd = lookEnd; g_killAt = killAt;
    memset(g_pub, 0, sizeof g_pub); memset(g_bar, 0, sizeof g_bar); ((unsigned char*)g_pub)[0x91] = ((unsigned char*)g_bar)[0x91] = 0xFE; g_kill = (unsigned char*)(killBar ? g_bar : g_pub) + 0x91;
    if (killAt == 0) *g_kill |= 1;
    return ((CAIStateGroup_GoToPub*)g_words)->Run(pos, *(const CRightHandedSet*)g_set);
}
#define CHECK(x) if (!(x)) { printf("0094a6d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    g_group = g_words; g_words[1] = (unsigned long)g_brain; g_brain[6] = 0x01230000; g_words[6] = (unsigned long)g_pub; g_words[8] = (unsigned long)g_bar;
    g_set[3] = 1.0f; g_set[4] = 2.0f; g_set[5] = 3.0f; g_here.X = 10.0f; g_here.Y = 20.0f; g_here.Z = 30.0f;
    CHECK(Run(2, 2, 3, 2) && g_moves == 3 && g_looks == 4 && g_freed == 0)
    CHECK(!Run(0, 3, 0, 2) && g_moves == 1 && g_looks == 0 && g_freed == 1)    // the walk fails
    CHECK(!Run(0, 2, 1, 1) && g_moves == 1 && g_looks == 2 && g_freed == 1)    // the look fails
    CHECK(!Run(0, 2, 0, 2, 0) && g_moves == 0 && g_freed == 1)                 // the pub is gone at the start
    CHECK(!Run(0, 2, 0, 2, 0, true) && g_moves == 0 && g_freed == 1)           // the bar is gone at the start
    CHECK(!Run(3, 2, 0, 2, 2) && g_moves == 2 && g_looks == 0 && g_freed == 1) // the pub goes on the way
    CHECK(!Run(3, 2, 0, 2, 2, true) && g_moves == 2 && g_freed == 1)
    CHECK(!Run(0, 2, 5, 2, 3) && g_moves == 1 && g_looks == 2 && g_freed == 1) // the pub goes during the look
    CHECK(!Run(0, 2, 5, 2, 3, true) && g_looks == 2 && g_freed == 1)
    g_words[6] = 0; CHECK(!Run(0, 2, 0, 2) && g_moves == 0 && g_freed == 1)
    g_words[6] = (unsigned long)g_pub; g_words[8] = 0; CHECK(!Run(0, 2, 0, 2) && g_moves == 0 && g_freed == 1)
    CHECK(g_wrong == 0)
    printf("0094a6d0_TEST PASS\n");
    return 0;
}
