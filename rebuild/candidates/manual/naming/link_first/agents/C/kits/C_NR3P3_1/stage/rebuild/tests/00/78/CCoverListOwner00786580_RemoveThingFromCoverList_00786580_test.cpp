// Behaviour test for 0x00786580 CTCSkeletalMorph::ClearSkeletalMorphs(long id), linked with the row's object (the test only declares the function):
// every morph with the id leaves the array (+0x10; the tail moves down one place, then the last morph's name is destroyed), the others keep their
// order, and Changed (+0x0c) is set in every case. No other byte of the component changes.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[256];
static void Log(char what, int index) { int n = (int)strlen(g_log); if (n < 250) { g_log[n] = what; g_log[n + 1] = (char)('0' + index); g_log[n + 2] = 0; } }
class CCharString { public: void* PStringData; ~CCharString(); const CCharString& operator=(const CCharString& other); };
struct SMorph { long ID; void* Name; float Strength; };
static SMorph g_morphs[8];
static int Slot(const CCharString* name) { return ((char*)name - (char*)g_morphs - 4) % (int)sizeof(SMorph) ? 9 : (int)(((char*)name - (char*)g_morphs) / (int)sizeof(SMorph)); }
CCharString::~CCharString() { Log('D', Slot(this)); }                                                                          // 0x0099EAE0
const CCharString& CCharString::operator=(const CCharString& other) { Log('=', Slot(this)); Log('<', Slot(&other)); PStringData = other.PStringData; return *this; }   // 0x0099EFB0
class CTCSkeletalMorph { public: unsigned char Data[0x24]; void ClearSkeletalMorphs(long id); };
static CTCSkeletalMorph g_component, g_expected;
static bool Run(const long* ids, int count, long id, const char* log, const int* left, int leftCount)
{
    g_log[0] = 0; memset(g_component.Data, 0x5A, sizeof(g_component.Data));
    for (int i = 0; i < 8; ++i) { g_morphs[i].ID = i < count ? ids[i] : 7; g_morphs[i].Name = (void*)(0x100 + i); g_morphs[i].Strength = i * 0.25f; }
    *(SMorph**)(g_component.Data + 0x10) = g_morphs; *(SMorph**)(g_component.Data + 0x14) = g_morphs + count; *(SMorph**)(g_component.Data + 0x18) = g_morphs + 8;
    g_expected = g_component; g_expected.Data[0x0c] = 1; *(SMorph**)(g_expected.Data + 0x14) = g_morphs + leftCount;
    g_component.ClearSkeletalMorphs(id);
    if (strcmp(g_log, log) != 0 || memcmp(&g_component, &g_expected, sizeof(g_component)) != 0) return false;
    for (int j = 0; j < leftCount; ++j)
        if (g_morphs[j].ID != ids[left[j]] || g_morphs[j].Name != (void*)(0x100 + left[j]) || g_morphs[j].Strength != left[j] * 0.25f) return false;
    return true;
}
int main()
{
    static const long a[5] = { 7, 1, 7, 7, 2 }; static const int aLeft[2] = { 1, 4 };
    CHECK(Run(a, 5, 7, "=0<1=1<2=2<3=3<4D4=1<2=2<3D3=1<2D2", aLeft, 2));
    static const long b[3] = { 3, 4, 7 }; static const int bLeft[2] = { 0, 1 };
    CHECK(Run(b, 3, 7, "D2", bLeft, 2));                    // the last morph: nothing to move
    static const int all[3] = { 0, 1, 2 };
    CHECK(Run(b, 3, 5, "", all, 3));                        // no such morph
    CHECK(Run(b, 3, 263, "", all, 3));                      // the whole number counts, not its low byte
    static const long c[3] = { -1, -1, -1 };
    CHECK(Run(c, 3, -1, "=0<1=1<2D2=0<1D1D0", all, 0));
    CHECK(Run(b, 0, 7, "", all, 0));                        // an empty array; morphs behind its end are not looked at
    printf("00786580_TEST PASS\n");
    return 0;
}
