// Behaviour test for 0x00BF97A0 vector<CEngineTexturePalette::CPaletteEntry>::resize(n): the entries behind n go, or empty ones are asked for at the end; the default entry is destroyed both times, linked with the row object.
#include <cstdio>
#include <cstring>
static int g_ctor = 0, g_dtor = 0;
class CCharString { public: const char* PStringData; CCharString(); ~CCharString(); const CCharString& operator=(const CCharString& o); };
CCharString::CCharString() { ++g_ctor; PStringData = "new"; }                 // stub: 0x0099E4B0
CCharString::~CCharString() { ++g_dtor; PStringData = 0; }                    // stub: 0x0099EAE0
const CCharString& CCharString::operator=(const CCharString& o) { PStringData = o.PStringData; return *this; }   // stub: 0x0099EFB0
class CEngineTexturePalette { public: struct CPaletteEntry; };
struct SEntry { unsigned long Index; const char* Name; };
typedef CEngineTexturePalette::CPaletteEntry TElem;
namespace std {
template <class T> class allocator;
template <class T, class A> class vector { public:
    T* Start; T* Finish; T* End;
    void resize(unsigned int n);                                              // the row
    T* erase(T* first, T* last);
    void _M_fill_insert(T* pos, unsigned int n, const T& x);
};
}
typedef std::vector<TElem, std::allocator<TElem> > TVec;
static int g_erase = 0, g_fill = 0; static SEntry *g_a, *g_b; static unsigned int g_n; static bool g_empty;
template <class T, class A> T* std::vector<T, A>::erase(T* first, T* last) { ++g_erase; g_a = (SEntry*)first; g_b = (SEntry*)last; return first; }   // stub: 0x00BF9420
template <class T, class A> void std::vector<T, A>::_M_fill_insert(T* pos, unsigned int n, const T& x)                                                // stub: 0x00BF95D0
{ ++g_fill; g_a = (SEntry*)pos; g_n = n; g_empty = strcmp(((const SEntry&)x).Name, "new") == 0 && g_dtor == g_ctor - 1; }
template TElem* std::vector<TElem, std::allocator<TElem> >::erase(TElem*, TElem*);
template void std::vector<TElem, std::allocator<TElem> >::_M_fill_insert(TElem*, unsigned int, const TElem&);

int main()
{
    SEntry a[8]; memset(a, 0, sizeof(a)); TVec v; v.Start = (TElem*)a; v.Finish = (TElem*)(a + 5); v.End = (TElem*)(a + 8);
    v.resize(2); bool ok = g_erase == 1 && g_fill == 0 && g_a == a + 2 && g_b == a + 5 && g_ctor == 1 && g_dtor == 1;
    v.resize(7); ok &= g_erase == 1 && g_fill == 1 && g_a == a + 5 && g_n == 2 && g_empty && g_ctor == 2 && g_dtor == 2;
    v.resize(5); ok &= g_erase == 1 && g_fill == 2 && g_n == 0 && g_ctor == 3 && g_dtor == 3;
    ok &= (SEntry*)v.Start == a && (SEntry*)v.Finish == a + 5;
    std::printf(ok ? "00bf97a0_TEST PASS\n" : "00bf97a0_TEST FAIL\n");
    return ok ? 0 : 1;
}
