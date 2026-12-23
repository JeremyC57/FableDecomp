// Behaviour test for 0x004E2ECF CExplosionDef::operator=: the base part and the containers are assigned in order, each member from its own place in the source; the plain fields are copied.
// Links with the row's object: the function is declared only; the called assignments are stubs that log what they get.
#include <stdio.h>
#include <string.h>

class CDefClassBase { public: CDefClassBase& operator=(const CDefClassBase&); };
class CExplosionRing;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector { public: vector& operator=(const vector&); };
template <class _Tp, class _Alloc = allocator<_Tp> > class list { public: list& operator=(const list&); };
}
class CExplosionDef { public: CExplosionDef& operator=(const CExplosionDef&); };

static int g_calls = 0;
static const char* g_to[8];
static const char* g_from[8];
static void Log(const void* to, const void* from) { if (g_calls < 8) { g_to[g_calls] = (const char*)to; g_from[g_calls] = (const char*)from; } ++g_calls; }
CDefClassBase& CDefClassBase::operator=(const CDefClassBase& other) { Log(this, &other); return *this; }
namespace std {
template <> vector<CExplosionRing >& vector<CExplosionRing >::operator=(const vector<CExplosionRing >& other) { Log(this, &other); return *this; }
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static unsigned long fromWords[28], toWords[28];
    char* from = (char*)fromWords;
    char* to = (char*)toWords;
    static const int offsets[2] = { 0, 0x58 };          // the base part, then the containers, in call order
    static const int copied[][2] = { { 0x28, 16 }, { 0x38, 1 }, { 0x3C, 28 }, { 0x64, 3 }, { 0x68, 8 } };          // first byte and length of the plain fields
    for (int i = 0; i < 112; ++i) { from[i] = (char)(i * 7 + 1); to[i] = (char)0xEE; }
    CHECK(&(*(CExplosionDef*)to = *(const CExplosionDef*)from) == (CExplosionDef*)to);
    CHECK(g_calls == 2);
    for (int c = 0; c < 2; ++c) CHECK(g_to[c] == to + offsets[c] && g_from[c] == from + offsets[c]);
    for (int r = 0; r < (int)(sizeof(copied) / sizeof(copied[0])); ++r) CHECK(memcmp(to + copied[r][0], from + copied[r][0], copied[r][1]) == 0);

    printf("004e2ecf_TEST PASS\n");
    return 0;
}
