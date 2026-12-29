// Behaviour test for 0x00B6CC90 std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::resize(unsigned int), linked with the row object.
#include <cstdio>
class CEngineLandscapeRenderer { public: struct CSubPatchSorterEntry { void* Patch; long Bits; }; };
typedef CEngineLandscapeRenderer::CSubPatchSorterEntry TEntry;
static int g_erase = 0, g_fill = 0; static TEntry* g_first; static TEntry* g_last; static unsigned int g_count; static bool g_zero;
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:
    T* Start; T* Finish; T* EndOfStorage;
    T* erase(T* first, T* last) { ++g_erase; g_first = first; g_last = last; Finish = first; return first; }                       // stubs: 0x00B6C0D0,
    void _M_fill_insert(T* pos, unsigned int n, const T& x) { ++g_fill; g_first = pos; g_count = n; g_zero = x.Patch == 0 && x.Bits == 0; }   // 0x00B6C840
    void resize(unsigned int n);                                              // the row
};
template <> void vector<TEntry>::resize(unsigned int n);
}

int main()
{
    static TEntry e[8]; std::vector<TEntry> v = { e, e + 5, e + 8 };
    TEntry* (std::vector<TEntry>::*erase)(TEntry*, TEntry*) = &std::vector<TEntry>::erase; void (std::vector<TEntry>::*fill)(TEntry*, unsigned int, const TEntry&) = &std::vector<TEntry>::_M_fill_insert;
    v.resize(3);
    bool ok = erase && fill && g_erase == 1 && g_fill == 0 && g_first == e + 3 && g_last == e + 5 && v.Finish == e + 3;
    g_zero = false; v.resize(7);
    ok &= g_erase == 1 && g_fill == 1 && g_first == e + 3 && g_count == 4 && g_zero;
    v.resize(3);
    ok &= g_erase == 1 && g_fill == 2 && g_count == 0;
    v.resize(0);
    ok &= g_erase == 2 && g_first == e && g_last == e + 3;
    std::printf(ok ? "00b6cc90_TEST PASS\n" : "00b6cc90_TEST FAIL\n");
    return ok ? 0 : 1;
}
