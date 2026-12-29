// Behaviour test for 0x00B2EBB0, the destructor of std::_List_base of the list of CCountedPointer<CCompositeSurfaceCache>, linked with the row object: every node's pointer is released (the last owner
// deletes the data and the counts), the node is freed, and at the end the head node is freed.
// `free`, operator delete and the data's delete function are recorders here.
#include <cstdio>

struct Event { char Kind; const void* What; };
static Event g_log[32]; static int g_n = 0;
static bool g_on = false;                                           // the run-time library frees too, before and after
static void Log(char kind, const void* what) { if (!g_on) return; if (g_n < 32) { g_log[g_n].Kind = kind; g_log[g_n].What = what; } ++g_n; }
extern "C" void __cdecl free(void* p) { Log('f', p); }
void operator delete(void* p) { Log('d', p); }
static void __fastcall DeleteData(void* data) { Log('x', data); }

class CCompositeSurfaceCache;
struct Info { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; ::Info* Info; };
typedef CCountedPointer<CCompositeSurfaceCache> Element;
struct Node { Node* Next; Node* Prev; void* Data; Info* Counts; };
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: Node* _M_node; ~_List_base(); };      // the row
}

int main()
{
    // three nodes: the only owner, one of two owners, an empty pointer
    static Node head, n[3]; static long data[2]; static Info counts[2];
    for (int i = 0; i < 2; ++i) { counts[i].RefCount = i + 1; counts[i].DeleteFunc = DeleteData; counts[i].Data = &data[i]; n[i].Data = &data[i]; n[i].Counts = &counts[i]; }
    head.Next = &n[0]; n[0].Next = &n[1]; n[1].Next = &n[2]; n[2].Next = &head; head.Prev = &n[2]; n[2].Prev = &n[1]; n[1].Prev = &n[0]; n[0].Prev = &head;
    typedef std::_List_base<Element, std::allocator<Element> > List;
    static Node* room; List* list = (List*)&room; room = &head;       // plain memory: the destructor runs only where the test calls it
    g_on = true;
    list->~List();
    const Event wanted[6] = { { 'x', &data[0] }, { 'd', &counts[0] }, { 'f', &n[0] }, { 'f', &n[1] }, { 'f', &n[2] }, { 'f', &head } };
    bool ok = g_n == 6 && counts[1].RefCount == 1;
    for (int i = 0; ok && i < 6; ++i) ok = g_log[i].Kind == wanted[i].Kind && g_log[i].What == wanted[i].What;
    head.Next = head.Prev = &head; g_n = 0;                         // an empty list: only the head goes
    list->~List();
    ok = ok && g_n == 1 && g_log[0].Kind == 'f' && g_log[0].What == &head;
    g_on = false;
    printf(ok ? "00b2ebb0_TEST PASS\n" : "00b2ebb0_TEST FAIL\n");
    return ok ? 0 : 1;
}
