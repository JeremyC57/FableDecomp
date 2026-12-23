// Behaviour test for 0x00471A77 COpinionDeedEffectsDef::operator=: the base part and the containers are assigned in order, each member from its own place in the source; the plain fields are copied.
// Links with the row's object: the function is declared only; the called assignments are stubs that log what they get.
#include <stdio.h>
#include <string.h>

class CParentDefClassBase { public: CParentDefClassBase& operator=(const CParentDefClassBase&); };
class COpinionTransientOffset; class COpinionDeedReactionDef; class CCharString;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector { public: vector& operator=(const vector&); };
template <class _Tp, class _Alloc = allocator<_Tp> > class list { public: list& operator=(const list&); };
}
class COpinionDeedEffectsDef { public: COpinionDeedEffectsDef& operator=(const COpinionDeedEffectsDef&); };

static int g_calls = 0;
static const char* g_to[8];
static const char* g_from[8];
static void Log(const void* to, const void* from) { if (g_calls < 8) { g_to[g_calls] = (const char*)to; g_from[g_calls] = (const char*)from; } ++g_calls; }
CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase& other) { Log(this, &other); return *this; }
namespace std {
template <> list<COpinionTransientOffset >& list<COpinionTransientOffset >::operator=(const list<COpinionTransientOffset >& other) { Log(this, &other); return *this; }
template <> vector<COpinionDeedReactionDef >& vector<COpinionDeedReactionDef >::operator=(const vector<COpinionDeedReactionDef >& other) { Log(this, &other); return *this; }
template <> vector<CCharString >& vector<CCharString >::operator=(const vector<CCharString >& other) { Log(this, &other); return *this; }
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static unsigned long fromWords[32], toWords[32];
    char* from = (char*)fromWords;
    char* to = (char*)toWords;
    static const int offsets[4] = { 0, 0x4C, 0x54, 0x64 };          // the base part, then the containers, in call order
    static const int copied[][2] = { { 0x3C, 16 }, { 0x50, 4 }, { 0x60, 4 }, { 0x70, 12 } };          // first byte and length of the plain fields
    for (int i = 0; i < 128; ++i) { from[i] = (char)(i * 7 + 1); to[i] = (char)0xEE; }
    CHECK(&(*(COpinionDeedEffectsDef*)to = *(const COpinionDeedEffectsDef*)from) == (COpinionDeedEffectsDef*)to);
    CHECK(g_calls == 4);
    for (int c = 0; c < 4; ++c) CHECK(g_to[c] == to + offsets[c] && g_from[c] == from + offsets[c]);
    for (int r = 0; r < (int)(sizeof(copied) / sizeof(copied[0])); ++r) CHECK(memcmp(to + copied[r][0], from + copied[r][0], copied[r][1]) == 0);
    for (int mask = 0; mask < 0x800; ++mask) {       // eleven one-bit flags at +0x7C; the other bits of the target stay
        *(unsigned short*)(from + 0x7C) = (unsigned short)mask;
        *(unsigned short*)(to + 0x7C) = (unsigned short)(0xF800 | (~mask & 0x7FF));
        *(COpinionDeedEffectsDef*)to = *(const COpinionDeedEffectsDef*)from;
        CHECK(*(unsigned short*)(to + 0x7C) == (0xF800 | mask));
    }
    printf("00471a77_TEST PASS\n");
    return 0;
}
