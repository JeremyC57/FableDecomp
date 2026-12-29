// Behaviour test for 0x00A54130 the destructor of std::_List_base<CIntelligentPointer<C3DAnimation2> >: clear, then give the head node back, linked with the row object.
#include <cstdio>
#include <cstdlib>
class C3DAnimation2; template <class T> class CIntelligentPointer;
static void* g_cleared = 0; static int g_clear = 0; static void* g_head = 0; static bool g_whole = false;
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: void* Node; void clear(); ~_List_base(); };                     // the destructor is the row
template <class T, class A> void _List_base<T, A>::clear() { ++g_clear; g_cleared = this; g_whole = Node == g_head; }   // stub: 0x00A53300
}
typedef std::_List_base<CIntelligentPointer<C3DAnimation2>, std::allocator<CIntelligentPointer<C3DAnimation2> > > TList;
template void TList::clear();

int main()
{
    // The row frees through the C function; a second block of the same size shows that the head really went back.
    void* place[1]; g_head = place[0] = malloc(0x140);
    ((TList*)place)->~TList();
    void* again = malloc(0x140);
    bool ok = g_clear == 1 && g_cleared == place && g_whole && again == g_head;
    place[0] = g_head = 0; ((TList*)place)->~TList();
    ok &= g_clear == 2;
    std::printf(ok ? "00a54130_TEST PASS\n" : "00a54130_TEST FAIL\n");
    return ok ? 0 : 1;
}
