// Behaviour of std::list<CCountedPointer<CSoundEmitterLH::CActiveSound> >::~list() 0x00AACD80: _List_base::clear() (0x00AACC60) once, then the head
// node is freed, unless it is null.
#include <cstdio>

template <class T> class CCountedPointer;
class CSoundEmitterLH { public: class CActiveSound; };
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: void clear(); void* Node; };
template <class T, class A> class list { public: ~list(); void* Node; };
}
typedef CCountedPointer<CSoundEmitterLH::CActiveSound> Element;
typedef std::_List_base<Element, std::allocator<Element> > Base;
typedef std::list<Element, std::allocator<Element> > List;

static int g_clears = 0;
static void* g_clearedThis = 0;
static void* g_freed = (void*)-1;
static bool g_hook = false;                                  // the CRT frees its own blocks before main
namespace std {
template <> void _List_base<Element, allocator<Element> >::clear() { ++g_clears; g_clearedThis = this; }
}
extern "C" void __cdecl free(void* p) { if (g_hook) g_freed = p; }

union Storage { void* Node; };

static bool Run(void* node, void* expected)
{
    Storage s; s.Node = node;
    g_clears = 0; g_clearedThis = 0; g_freed = (void*)-1;
    g_hook = true;
    ((List*)&s)->~List();
    g_hook = false;
    return g_clears == 1 && g_clearedThis == &s && g_freed == expected;
}

int main()
{
    int node = 0;
    bool with = Run(&node, &node);
    bool without = Run(0, (void*)-1);
    if (with && without) { std::printf("ONREADFINISHED_OK\n"); return 0; }
    std::printf("FAIL with=%d without=%d\n", with, without);
    return 1;
}
