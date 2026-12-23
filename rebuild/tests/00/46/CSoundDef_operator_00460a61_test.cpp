// Behaviour test for 0x00460A61 CSoundDef::operator=: the base part and the containers are assigned in order, each member from its own place in the source; the plain fields are copied.
// Links with the row's object: the function is declared only; the called assignments are stubs that log what they get.
#include <stdio.h>
#include <string.h>

class CParentDefClassBase { public: CParentDefClassBase& operator=(const CParentDefClassBase&); };
class CSoundBankEntry; class CAtmosBankEntry; class CMusicEntry; class CMusicSetEntry; class CReverbEnvironmentEntry;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector { public: vector& operator=(const vector&); };
template <class _Tp, class _Alloc = allocator<_Tp> > class list { public: list& operator=(const list&); };
}
class CSoundDef { public: CSoundDef& operator=(const CSoundDef&); };

static int g_calls = 0;
static const char* g_to[8];
static const char* g_from[8];
static void Log(const void* to, const void* from) { if (g_calls < 8) { g_to[g_calls] = (const char*)to; g_from[g_calls] = (const char*)from; } ++g_calls; }
CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase& other) { Log(this, &other); return *this; }
namespace std {
template <> vector<CSoundBankEntry >& vector<CSoundBankEntry >::operator=(const vector<CSoundBankEntry >& other) { Log(this, &other); return *this; }
template <> vector<CAtmosBankEntry >& vector<CAtmosBankEntry >::operator=(const vector<CAtmosBankEntry >& other) { Log(this, &other); return *this; }
template <> vector<CMusicEntry >& vector<CMusicEntry >::operator=(const vector<CMusicEntry >& other) { Log(this, &other); return *this; }
template <> vector<CMusicSetEntry >& vector<CMusicSetEntry >::operator=(const vector<CMusicSetEntry >& other) { Log(this, &other); return *this; }
template <> vector<CReverbEnvironmentEntry >& vector<CReverbEnvironmentEntry >::operator=(const vector<CReverbEnvironmentEntry >& other) { Log(this, &other); return *this; }
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static unsigned long fromWords[33], toWords[33];
    char* from = (char*)fromWords;
    char* to = (char*)toWords;
    static const int offsets[6] = { 0, 0x3C, 0x48, 0x54, 0x60, 0x6C };          // the base part, then the containers, in call order
    static const int copied[][2] = { { 0x78, 12 } };          // first byte and length of the plain fields
    for (int i = 0; i < 132; ++i) { from[i] = (char)(i * 7 + 1); to[i] = (char)0xEE; }
    CHECK(&(*(CSoundDef*)to = *(const CSoundDef*)from) == (CSoundDef*)to);
    CHECK(g_calls == 6);
    for (int c = 0; c < 6; ++c) CHECK(g_to[c] == to + offsets[c] && g_from[c] == from + offsets[c]);
    for (int r = 0; r < (int)(sizeof(copied) / sizeof(copied[0])); ++r) CHECK(memcmp(to + copied[r][0], from + copied[r][0], copied[r][1]) == 0);

    printf("00460a61_TEST PASS\n");
    return 0;
}
