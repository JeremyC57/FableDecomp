// Links the row's object: CContainmentVolume::IsContainingPartOfSphere gives a CIsContainingPartOfSphere (centre and radius) to IsContaining, whose answer is passed on.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" bool __fastcall Row(const void* self, int, const float* centre, float radius);
#pragma comment(linker, "/alternatename:@Row@16=?IsContainingPartOfSphere@CContainmentVolume@@QBE_NABVC3DVector@@M@Z")
static char g_self[4]; static bool g_answer;
// The member template that the row calls. VC7.1 writes an /alternatename line for it into the row's object, so the test has the function under its own name.
class CIsContainingPartOfSphere;
class CContainmentVolume { template <class T> bool IsContaining(const T& test) const; };
template <class T> bool CContainmentVolume::IsContaining(const T& test) const
{ const float* f = (const float*)&test; CHECK((const char*)this == g_self); CHECK(f[0] == 1.5f && f[1] == -2.0f && f[2] == 30.0f && f[3] == 0.25f); return g_answer; }
template bool CContainmentVolume::IsContaining<CIsContainingPartOfSphere>(const CIsContainingPartOfSphere& test) const;
int main()
{
    float centre[4] = { 1.5f, -2.0f, 30.0f, 99.0f };
    g_answer = true; CHECK(Row(g_self, 0, centre, 0.25f)); g_answer = false; CHECK(!Row(g_self, 0, centre, 0.25f));
    CHECK(centre[0] == 1.5f && centre[1] == -2.0f && centre[2] == 30.0f && centre[3] == 99.0f);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a754a0_TEST PASS\n");
    return 0;
}
