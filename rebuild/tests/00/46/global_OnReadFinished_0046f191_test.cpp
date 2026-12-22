// Behaviour of std::vector<CAbilityButtonGuiDef>::_M_clear 0x0046F191: the elements are destroyed as one range [start, finish), then the block is freed when there is one.
#include <stdio.h>
class CAbilityButtonGuiDef;   // only pointers are used
struct Access;
namespace std {
struct __false_type { };
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector {
public:
    T* Start; T* Finish; T* End;
protected:
    void _M_clear();                    // only declared: the row's object defines it
    friend struct ::Access;
};
template <class It> void __fastcall __destroy_aux(It first, It last, const __false_type&);
}
struct Access { static void Clear(std::vector<CAbilityButtonGuiDef>& v) { v._M_clear(); } };

static int g_destroy_hits = 0, g_free_hits = 0, g_free_hook = 0;   // the CRT frees its own blocks before main: count only the frees under test
static void* g_first = 0; static void* g_last = 0; static void* g_freed = 0;
namespace std {
template <> void __fastcall __destroy_aux<CAbilityButtonGuiDef*>(CAbilityButtonGuiDef* first, CAbilityButtonGuiDef* last, const __false_type&)
{
    g_destroy_hits++; g_first = first; g_last = last;
}
}
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return;
    g_free_hits++; g_freed = p;
}

int main(void)
{
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)
    long storage[2]; CAbilityButtonGuiDef* first = (CAbilityButtonGuiDef*)storage; CAbilityButtonGuiDef* last = (CAbilityButtonGuiDef*)(storage + 1);

    // a block: both calls run
    std::vector<CAbilityButtonGuiDef> a;
    a.Start = first; a.Finish = last; a.End = last;
    Access::Clear(a);
    if (g_destroy_hits != 1 || g_first != first || g_last != last || g_free_hits != 1 || g_freed != first) { printf("FAIL_0046f191 block\n"); return 1; }

    // no block: the destroy call runs, nothing is freed
    std::vector<CAbilityButtonGuiDef> b;
    b.Start = 0; b.Finish = 0; b.End = 0;
    Access::Clear(b);
    if (g_destroy_hits != 2 || g_first != 0 || g_last != 0 || g_free_hits != 1) { printf("FAIL_0046f191 empty\n"); return 1; }

    printf("OK_0046f191_PASS\n");
    return 0;
}
