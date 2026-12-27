// Behaviour test for 0x006AFBF0 CTCPhysicsBase::DrawGetPhysicsDebugInfo: runs the row's own function on a body whose five asked functions answer from a bit mask.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
bool GDisplayPhysicsDebug;
static int g_mask = 0, g_asked = 0; static void* g_self = 0;
#define ASK(n, bit) static bool __fastcall Ask##n(void* self) { g_self = self; ++g_asked; return (g_mask & bit) != 0; }
ASK(56, 1) ASK(55, 2) ASK(57, 4) ASK(60, 8) ASK(52, 16)
class CThingPhysicalDebugInfo;
class CTCPhysicsBase { public: virtual bool DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo& info) const; };
int main()
{
    static void* table[97]; table[56] = (void*)Ask56; table[55] = (void*)Ask55; table[57] = (void*)Ask57; table[60] = (void*)Ask60; table[52] = (void*)Ask52;
    static unsigned char body[0x40], info[12]; *(void**)body = table; const CTCPhysicsBase* self = (const CTCPhysicsBase*)body; CThingPhysicalDebugInfo& out = *(CThingPhysicalDebugInfo*)info;
    std::memset(info, 0xaa, sizeof(info));
    CHECK(!self->CTCPhysicsBase::DrawGetPhysicsDebugInfo(out) && g_asked == 0 && info[0] == 0xaa && info[8] == 0xaa);
    GDisplayPhysicsDebug = true;
    for (int m = 0; m < 64; ++m) {
        g_mask = m & 31; body[0x3c] = (unsigned char)(m >> 5 | 0x02); std::memset(info, 0xaa, sizeof(info)); g_asked = 0;
        CHECK(self->CTCPhysicsBase::DrawGetPhysicsDebugInfo(out) && g_asked == 5 && g_self == body);
        CHECK(info[1] == (m & 1) && info[0] == (m >> 1 & 1) && info[8] == (m >> 5) && info[9] == (m >> 2 & 1) && info[10] == (m >> 3 & 1) && info[11] == (m >> 4 & 1));
        CHECK(info[4] == 0xaa);                                     // Type is not set here
    }
    std::printf(g_failed ? "006afbf0_TEST FAIL\n" : "006afbf0_TEST PASS\n");
    return g_failed;
}
