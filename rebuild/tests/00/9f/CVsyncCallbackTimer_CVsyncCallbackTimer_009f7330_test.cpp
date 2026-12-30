// Behaviour test for 0x009F7330 CVsyncCallbackTimer::~CVsyncCallbackTimer (links the source object): ClearAllQueries first,
// then PendingQueories (+0x08), then FreeQueoryObjects (+0x04), each clearing its nodes before freeing its head.
#include "fable_compiler.h"
#include <cstdio>
#include <cstdlib>
#include <new>

struct IDirect3DDevice9;
struct CPendingQueryList {
    void* _M_node;
    ~CPendingQueryList();                  // the row's object has it
};
int main();
class CVsyncCallbackTimer {
public:
    struct CPendingQuery;
    ~CVsyncCallbackTimer();
private:
    friend int ::main();
    void ClearAllQueries();
    IDirect3DDevice9* Device; CPendingQueryList FreeQueoryObjects; CPendingQueryList PendingQueories; long PendingFrame; long FinishedFrame;
};

namespace std { template <class T> class allocator; template <class T, class A> class _List_base;
template <> class _List_base<CVsyncCallbackTimer::CPendingQuery, allocator<CVsyncCallbackTimer::CPendingQuery> > { public: void clear(); }; }
typedef std::_List_base<CVsyncCallbackTimer::CPendingQuery, std::allocator<CVsyncCallbackTimer::CPendingQuery> > CPendingQueryListBase;
static int g_order[8]; static int g_n = 0;
static unsigned char g_buf[0x14];
void CVsyncCallbackTimer::ClearAllQueries() { g_order[g_n++] = (this == (CVsyncCallbackTimer*)g_buf) ? 100 : -1; }
void CPendingQueryListBase::clear() { g_order[g_n++] = (int)((unsigned char*)this - g_buf); }

int main()
{
    CVsyncCallbackTimer* t = (CVsyncCallbackTimer*)g_buf;
    t->FreeQueoryObjects._M_node = std::malloc(16);
    t->PendingQueories._M_node = 0;
    t->~CVsyncCallbackTimer();
    if (g_n != 3 || g_order[0] != 100 || g_order[1] != 8 || g_order[2] != 4) { std::printf("009f7330_TEST FAIL\n"); return 1; }
    std::printf("009f7330_TEST PASS\n");
    return 0;
}
