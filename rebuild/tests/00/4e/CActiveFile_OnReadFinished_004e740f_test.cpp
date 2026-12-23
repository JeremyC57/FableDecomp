// Behaviour test for 0x004E740F std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::_M_clear(): the block is freed once, and an empty vector frees nothing.
// Links with the row's object: the member is declared only; free is the hooked stub below.
#include <stdio.h>

static int g_hook = 0;                       // the run-time library frees blocks of its own before main
static int g_frees = 0;
static void* g_freed = 0;
extern "C" void __cdecl free(void* p) { if (g_hook) { ++g_frees; g_freed = p; } }

class CSkeletalMorphs { public: class CEntry { public: unsigned long Words[2]; }; };
namespace std {
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
protected:
    void _M_clear();
};
}
typedef std::pair<unsigned long, CSkeletalMorphs::CEntry> Element;

class CTestVector : public std::vector<Element> {
public:
    void Clear() { _M_clear(); }
};

int main()
{
    static char block[64];
    CTestVector v;
    g_hook = 1;
    v._M_start = (Element*)block;
    v._M_finish = (Element*)(block + 48);
    v._M_end_of_storage = (Element*)(block + 64);
    v.Clear();
    if (g_frees != 1 || g_freed != block) { printf("FAIL free %d\n", g_frees); return 1; }

    g_frees = 0;
    v._M_start = 0;                          // no block
    v._M_finish = 0;
    v.Clear();
    if (g_frees != 0) { printf("FAIL empty %d\n", g_frees); return 1; }
    g_hook = 0;
    printf("004e740f_TEST PASS\n");
    return 0;
}
