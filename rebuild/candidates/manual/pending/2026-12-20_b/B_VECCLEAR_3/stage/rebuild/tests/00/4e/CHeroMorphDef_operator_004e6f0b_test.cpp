// Behaviour test for 0x004E6F0B CHeroMorphDef::operator=: the base part and the containers are assigned in order, each member from its own place in the source; the plain fields are copied.
// Links with the row's object: the function is declared only; the called assignments are stubs that log what they get.
#include <stdio.h>
#include <string.h>

class CDefClassBase { public: CDefClassBase& operator=(const CDefClassBase&); };
enum EHeroMorphType { };
class CTextureMorphEntry;
class CSkeletalMorphs { public: class CEntry; };
class CParticleMorphs { public: class CEntry; };
namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector { public: vector& operator=(const vector&); };
template <class _Tp, class _Alloc = allocator<_Tp> > class list { public: list& operator=(const list&); };
}
class CHeroMorphDef { public: CHeroMorphDef& operator=(const CHeroMorphDef&); };

static int g_calls = 0;
static const char* g_to[8];
static const char* g_from[8];
static void Log(const void* to, const void* from) { if (g_calls < 8) { g_to[g_calls] = (const char*)to; g_from[g_calls] = (const char*)from; } ++g_calls; }
CDefClassBase& CDefClassBase::operator=(const CDefClassBase& other) { Log(this, &other); return *this; }
namespace std {
template <> vector<std::pair<EHeroMorphType, CTextureMorphEntry> >& vector<std::pair<EHeroMorphType, CTextureMorphEntry> >::operator=(const vector<std::pair<EHeroMorphType, CTextureMorphEntry> >& other) { Log(this, &other); return *this; }
template <> vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >& vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::operator=(const vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >& other) { Log(this, &other); return *this; }
template <> vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >& vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >::operator=(const vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >& other) { Log(this, &other); return *this; }
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static unsigned long fromWords[26], toWords[26];
    char* from = (char*)fromWords;
    char* to = (char*)toWords;
    static const int offsets[5] = { 0, 0x28, 0x38, 0x48, 0x58 };          // the base part, then the containers, in call order
    static const int copied[][2] = { { 0x35, 1 }, { 0x45, 1 }, { 0x55, 1 }, { 0x65, 1 } };          // first byte and length of the plain fields
    for (int i = 0; i < 104; ++i) { from[i] = (char)(i * 7 + 1); to[i] = (char)0xEE; }
    CHECK(&(*(CHeroMorphDef*)to = *(const CHeroMorphDef*)from) == (CHeroMorphDef*)to);
    CHECK(g_calls == 5);
    for (int c = 0; c < 5; ++c) CHECK(g_to[c] == to + offsets[c] && g_from[c] == from + offsets[c]);
    for (int r = 0; r < (int)(sizeof(copied) / sizeof(copied[0])); ++r) CHECK(memcmp(to + copied[r][0], from + copied[r][0], copied[r][1]) == 0);

    printf("004e6f0b_TEST PASS\n");
    return 0;
}
