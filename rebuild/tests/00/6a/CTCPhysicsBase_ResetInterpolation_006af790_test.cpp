// Behaviour test for 0x006AF790 CTCPhysicsBase::ResetInterpolation: runs the row's own function.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
class CWorld { public: static long __fastcall GetFrame(); };
static long g_frame = 0; static int g_worlds = 0; static const void* g_self = 0; static CWorld g_world;
long __fastcall CWorld::GetFrame() { return g_frame; }
class CTCBase { protected: CWorld& GetWorld() const; };
CWorld& CTCBase::GetWorld() const { ++g_worlds; g_self = this; return g_world; }
class CTCPhysicsBase { public: virtual void ResetInterpolation(); };
int main()
{
    static float body[16]; long* words = (long*)body; unsigned char* bytes = (unsigned char*)body;
    body[3] = 1.0f; body[4] = -2.0f; body[5] = 3.5f; body[6] = body[7] = body[8] = 9.0f; words[9] = 7; body[10] = 4.0f; bytes[0x3c] = 0x51; g_frame = 1234;
    ((CTCPhysicsBase*)body)->CTCPhysicsBase::ResetInterpolation();
    CHECK(body[6] == 1.0f && body[7] == -2.0f && body[8] == 3.5f && body[3] == 1.0f && body[5] == 3.5f);
    CHECK(words[9] == 1234 && g_worlds == 1 && g_self == body && body[10] == 4.0f);
    CHECK(bytes[0x3c] == 0x53);                                     // OldMoving takes Moving; the other bits stay
    bytes[0x3c] = 0x52;
    ((CTCPhysicsBase*)body)->CTCPhysicsBase::ResetInterpolation();
    CHECK(bytes[0x3c] == 0x50);
    std::printf(g_failed ? "006af790_TEST FAIL\n" : "006af790_TEST PASS\n");
    return g_failed;
}
