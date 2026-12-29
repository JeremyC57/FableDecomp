// Behaviour test for 0x00A544C0 the destructor of std::list<CIntelligentPointer<C3DAnimation2> >: clear, then give the head node back, linked with the row object.
#include <cstdio>
#include <cstdlib>
class C3DAnimation2; template <class T> class CIntelligentPointer;
static void* g_cleared = 0; static int g_clear = 0; static void* g_head = 0; static bool g_whole = false;
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: void* Node; void clear(); ~_List_base(); };
template <class T, class A> void _List_base<T, A>::clear() { ++g_clear; g_cleared = this; g_whole = Node == g_head; }   // stub: 0x00A53300
template <class T, class A = allocator<T> > class list : public _List_base<T, A> { public: ~list(); };                 // the row
}
typedef CIntelligentPointer<C3DAnimation2> TPointer;
template void std::_List_base<TPointer, std::allocator<TPointer> >::clear();

int main()
{
    // The row frees through the C function; a second block of the same size shows that the head really went back.
    void* place[1]; std::list<TPointer>* list = (std::list<TPointer>*)place;
    g_head = place[0] = malloc(0x140);
    list->~list();
    void* again = malloc(0x140);
    bool ok = g_clear == 1 && g_cleared == place && g_whole && again == g_head;
    std::printf(ok ? "00a544c0_TEST PASS\n" : "00a544c0_TEST FAIL\n");
    return ok ? 0 : 1;
}
