// Behaviour test for 0x007A3C80 std::list<CCountedPointer<CTCWillLightning::CLightningBeam> >::~list(). It links the row's own object: the elements are cleared once,
// then the sentinel node is given back, when there is one. clear 0x007A3910 and free are stand-ins.
#include <stdio.h>
class CTCWillLightning { public: class CLightningBeam; };
template <class T> class CCountedPointer;
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: void* _M_node; void clear(); };
template <class T, class A> class list : public _List_base<T, A> { public: ~list(); };
}
typedef CCountedPointer<CTCWillLightning::CLightningBeam> TBeam;
typedef std::_List_base<TBeam, std::allocator<TBeam> > TBase;
typedef std::list<TBeam, std::allocator<TBeam> > TList;
static int g_cleared, g_hook; static void* g_this; static void* g_freed;
template <> void TBase::clear() { ++g_cleared; g_this = this; if (g_freed != (void*)1) g_cleared += 100; }
extern "C" void __cdecl free(void* p) { if (g_hook) g_freed = p; }
int main()
{
    int slot = 0;
    void* node = &slot;
    g_freed = (void*)1; g_hook = 1;
    ((TList*)&node)->~TList();
    bool full = g_cleared == 1 && g_this == &node && g_freed == &slot;
    node = 0; g_cleared = 0; g_freed = (void*)1;
    ((TList*)&node)->~TList();
    bool empty = g_cleared == 1 && g_freed == (void*)1;
    g_hook = 0;
    printf(full && empty ? "007a3c80_TEST PASS\n" : "FAIL cleared %d freed %p\n", g_cleared, g_freed);
    return 0;
}
