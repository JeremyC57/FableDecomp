// Behaviour test for 0x00456244 CTextureReplacementDef::Copy(const CDefClassBase*), linked with the object of the row: the base class part is
// assigned first, then the entries (+0x28); both assignments are recorders here, and the function itself changes nothing in either object.
#include <cstdio>
#include <cstring>

static char g_log[16]; static int g_n = 0; static const void* g_to[16]; static const void* g_from[16];
static void Log(char what, const void* to, const void* from) { if (g_n < 15) { g_log[g_n] = what; g_to[g_n] = to; g_from[g_n++] = from; g_log[g_n] = 0; } }
class CDefClassBase { public: CDefClassBase& operator=(const CDefClassBase& other); };
CDefClassBase& CDefClassBase::operator=(const CDefClassBase& other) { Log('B', this, &other); return *this; }
class CTextureReplacementDef { public:
    class CEntry { public: long OriginalTexture; long NewTexture; };
    virtual void Copy(const CDefClassBase* other);
};
namespace std {
template <class T> class allocator;
template <class T, class A> class vector { public: void* Start; vector& operator=(const vector& other); };
template <> vector<CTextureReplacementDef::CEntry, allocator<CTextureReplacementDef::CEntry> >&
vector<CTextureReplacementDef::CEntry, allocator<CTextureReplacementDef::CEntry> >::operator=(const vector& other) { Log('V', this, &other); return *this; }
}
static int Fail(int line) { std::printf("FAIL line %d log %s\n", line, g_log); return 1; }
int main()
{
    static unsigned char to[0x40], from[0x40], keep[0x40]; unsigned i;
    for (i = 0; i < sizeof to; ++i) { to[i] = keep[i] = (unsigned char)(i * 5 + 1); from[i] = (unsigned char)(i * 3 + 2); }
    ((CTextureReplacementDef*)to)->CTextureReplacementDef::Copy((const CDefClassBase*)from);
    if (std::strcmp(g_log, "BV") != 0) return Fail(__LINE__);
    if (g_to[0] != to || g_from[0] != from) return Fail(__LINE__);
    if (g_to[1] != to + 0x28 || g_from[1] != from + 0x28) return Fail(__LINE__);
    if (std::memcmp(to, keep, sizeof to) != 0) return Fail(__LINE__);
    for (i = 0; i < sizeof from; ++i) if (from[i] != (unsigned char)(i * 3 + 2)) return Fail(__LINE__);
    std::printf("CTextureReplacementDef_00456244_TEST PASS\n");
    return 0;
}
