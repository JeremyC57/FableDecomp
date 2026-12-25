// Behaviour test for 0x006B0150 CTCPhysicsBase::OnDroppedFromUpdateList: runs the row's own function.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
namespace NGraphicAppearance { class CTCGraphicAppearance { public: void SetActivePersistenceFlags(unsigned long flags); }; }
static int g_calls = 0; static void* g_self = 0; static unsigned long g_flags = 99;
void NGraphicAppearance::CTCGraphicAppearance::SetActivePersistenceFlags(unsigned long flags) { ++g_calls; g_self = this; g_flags = flags; }
class CTCPhysicsBase { public: virtual void OnDroppedFromUpdateList(); };
int main()
{
    static unsigned char thing[0x98], body[0x40], appearance[4]; *(void**)(body + 4) = thing;
    ((CTCPhysicsBase*)body)->CTCPhysicsBase::OnDroppedFromUpdateList();
    CHECK(g_calls == 0);                                            // no graphic appearance
    *(void**)(thing + 0x64) = appearance;
    ((CTCPhysicsBase*)body)->CTCPhysicsBase::OnDroppedFromUpdateList();
    CHECK(g_calls == 1 && g_self == appearance && g_flags == 0);
    std::printf(g_failed ? "006b0150_TEST FAIL\n" : "006b0150_TEST PASS\n");
    return g_failed;
}
