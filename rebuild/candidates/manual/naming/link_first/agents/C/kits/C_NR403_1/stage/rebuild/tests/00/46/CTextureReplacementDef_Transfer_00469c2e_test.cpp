// Behaviour test for 0x00469C2E CTextureReplacementDef::Transfer(CPersistContext&), linked with the object of the row: the entries (+0x28) go through
// CPersistContext::TransferVector of the context that is given, once; the function itself changes nothing in either object.
#include <cstdio>
#include <cstring>

namespace std {
template <class T> class allocator;
template <class T, class A> class vector { public: void* Start; };
}
class CPersistContext { public: template <class T> void TransferVector(std::vector<T, std::allocator<T> >& items); };
class CTextureReplacementDef { public:
    class CEntry { public: long OriginalTexture; long NewTexture; };
    virtual void Transfer(CPersistContext& context);
};
typedef CTextureReplacementDef::CEntry TEntry;
static int g_calls = 0; static const void* g_context = 0; static const void* g_items = 0;
template <> void CPersistContext::TransferVector<TEntry>(std::vector<TEntry, std::allocator<TEntry> >& items) { ++g_calls; g_context = this; g_items = &items; }
static int Fail(int line) { std::printf("FAIL line %d calls %d\n", line, g_calls); return 1; }
int main()
{
    static unsigned char def[0x40], context[0x40]; unsigned i;
    for (i = 0; i < sizeof def; ++i) { def[i] = (unsigned char)(i * 5 + 1); context[i] = (unsigned char)(i * 3 + 2); }
    ((CTextureReplacementDef*)def)->CTextureReplacementDef::Transfer(*(CPersistContext*)context);
    if (g_calls != 1) return Fail(__LINE__);
    if (g_context != context) return Fail(__LINE__);
    if (g_items != def + 0x28) return Fail(__LINE__);
    for (i = 0; i < sizeof def; ++i) if (def[i] != (unsigned char)(i * 5 + 1) || context[i] != (unsigned char)(i * 3 + 2)) return Fail(__LINE__);
    std::printf("00469c2e_TEST PASS\n");
    return 0;
}
