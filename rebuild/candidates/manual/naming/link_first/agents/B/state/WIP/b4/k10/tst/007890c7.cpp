// Behaviour test for 0x007890C7 std::vector<std::pair<CIntelligentPointer<CThing>, long>>::_M_clear(): the elements are destroyed as one range (first, last), then the block is freed once, and an empty vector frees nothing.
// Links with the row's object: the member is declared only; the range destroy and free is the hooked stub below.
#include <stdio.h>

static int g_hook = 0;                       // the run-time library frees blocks of its own before main
static int g_frees = 0;
static void* g_freed = 0;
extern "C" void __cdecl free(void* p) { if (g_hook) { ++g_frees; g_freed = p; } }

class CThing;
template <class T> class CIntelligentPointer;
namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
protected:
    void _M_clear();
};
template <class _ForwardIterator> void __fastcall __destroy_aux(_ForwardIterator, _ForwardIterator, const __false_type&);
}
typedef std::pair<CIntelligentPointer<CThing>, long> Element;

static int g_ranges = 0;
static void* g_first = 0;
static void* g_last = 0;
namespace std {
template <> void __fastcall __destroy_aux<Element*>(Element* first, Element* last, const __false_type&) { ++g_ranges; g_first = first; g_last = last; if (g_frees) g_ranges = 100; }
}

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
    if (g_ranges != 1 || g_first != block || g_last != block + 48) { printf("FAIL range %d\n", g_ranges); return 1; }   // before the free
    if (g_frees != 1 || g_freed != block) { printf("FAIL free %d\n", g_frees); return 1; }

    g_frees = 0;
    g_ranges = 0;
    v._M_start = 0;                          // no block
    v._M_finish = 0;
    v.Clear();
    if (g_frees != 0) { printf("FAIL empty %d\n", g_frees); return 1; }
    if (g_ranges != 1 || g_first != 0 || g_last != 0) { printf("FAIL empty range %d\n", g_ranges); return 1; }
    g_hook = 0;
    printf("AUTO_TINY_007890c7_TEST PASS\n");
    return 0;
}
