// Behaviour test for 0x006AF6D0 CTCPhysicsBase::SetThingStandingOn: runs the row's own function.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static int g_calls = 0; static void* g_self = 0; static void* g_on = (void*)1;
static void __fastcall StandOn(void* self, int, void* other) { ++g_calls; g_self = self; g_on = other; }
class CTCPhysicsBase { public: void SetThingStandingOn(const CTCPhysicsBase* other) const; };
int main()
{
    static void* things[64]; things[37] = (void*)StandOn; static void* thing[4]; static void* otherThing[4]; thing[0] = things;
    static void* body[16]; static void* other[16]; body[1] = thing; other[1] = otherThing;
    ((const CTCPhysicsBase*)body)->SetThingStandingOn((const CTCPhysicsBase*)other);
    CHECK(g_calls == 1 && g_self == thing && g_on == otherThing);
    ((const CTCPhysicsBase*)body)->SetThingStandingOn(0);
    CHECK(g_calls == 2 && g_self == thing && g_on == 0);
    std::printf(g_failed ? "006af6d0_TEST FAIL\n" : "006af6d0_TEST PASS\n");
    return g_failed;
}
