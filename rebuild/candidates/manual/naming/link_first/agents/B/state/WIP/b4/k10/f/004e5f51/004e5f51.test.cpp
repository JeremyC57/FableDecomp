// Behaviour test for 0x004E5F51 CReplaceableMeshDef::Copy: the base part and the containers are assigned in order, each member from its own place in the source.
// Links with the row's object: the function is declared only; the called assignments are stubs that log what they get.
#include <stdio.h>
#include <string.h>

class CDefClassBase { public: CDefClassBase& operator=(const CDefClassBase&); };
class CEngineGraphic;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector { public: vector& operator=(const vector&); };
template <class _Tp, class _Alloc = allocator<_Tp> > class list { public: list& operator=(const list&); };
}
class CReplaceableMeshDef { public: virtual void Copy(const CDefClassBase*); };

static int g_calls = 0;
static const char* g_to[8];
static const char* g_from[8];
static void Log(const void* to, const void* from) { if (g_calls < 8) { g_to[g_calls] = (const char*)to; g_from[g_calls] = (const char*)from; } ++g_calls; }
CDefClassBase& CDefClassBase::operator=(const CDefClassBase& other) { Log(this, &other); return *this; }
namespace std {
template <> vector<CEngineGraphic >& vector<CEngineGraphic >::operator=(const vector<CEngineGraphic >& other) { Log(this, &other); return *this; }
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static unsigned long fromWords[13], toWords[13];
    char* from = (char*)fromWords;
    char* to = (char*)toWords;
    static const int offsets[2] = { 0, 0x28 };          // the base part, then the containers, in call order
    for (int i = 0; i < 52; ++i) { from[i] = (char)(i * 7 + 1); to[i] = (char)0xEE; }
    ((CReplaceableMeshDef*)to)->CReplaceableMeshDef::Copy((const CDefClassBase*)from);
    CHECK(g_calls == 2);
    for (int c = 0; c < 2; ++c) CHECK(g_to[c] == to + offsets[c] && g_from[c] == from + offsets[c]);

    printf("PARITY_OK\n");
    return 0;
}
