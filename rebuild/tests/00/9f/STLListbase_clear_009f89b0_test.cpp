// Behaviour test for 0x009F89B0 std::_List_base<CGraphicBankManager::CGraphicDataBankInfo>::clear(), linked with the row's object: every entry gives up its
// bank (the last reference: the release function, then operator delete on the count block) and its handle string, its node is freed, and the sentinel is
// linked to itself.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
struct Node { Node* next; Node* prev; long init[11]; long handle; void* data; Block* info; };        // the 0x38 bytes of CGraphicDataBankInfo behind two links
static int g_deletes = 0, g_frees = 0, g_releases = 0; static void *g_deleted[8], *g_freed[8], *g_released[8];
void operator delete(void* p) { if (g_deletes < 8) g_deleted[g_deletes] = p; ++g_deletes; }
static int g_kept = 0;       // a node that still names its bank when it is freed

static void __fastcall Release(void* p) { if (g_releases < 8) g_released[g_releases] = p; ++g_releases; }
static Node g_s, g_n[3]; static Block g_b[2]; static int g_banks[2];
extern "C" void __cdecl free(void* p) { if ((Node*)p >= g_n && (Node*)p < g_n + 3 && (((Node*)p)->data || ((Node*)p)->info)) ++g_kept; if (g_frees < 8) g_freed[g_frees] = p; ++g_frees; }
static void Build()      // three entries: the last reference of a bank, one of two references, no bank
{
    g_deletes = g_frees = g_releases = 0;
    for (int i = 0; i < 3; ++i) {
        g_n[i].next = i == 2 ? &g_s : &g_n[i + 1]; g_n[i].prev = i == 0 ? &g_s : &g_n[i - 1]; g_n[i].handle = 70 + i;
        g_n[i].data = i == 2 ? 0 : &g_banks[i]; g_n[i].info = i == 2 ? 0 : &g_b[i];
        if (i < 2) { g_b[i].RefCount = i + 1; g_b[i].DeleteFunc = Release; g_b[i].Data = &g_banks[i]; }
    }
    g_s.next = &g_n[0]; g_s.prev = &g_n[2];
}
class CGraphicBankManager { public: class CGraphicDataBankInfo; };
class CCharString { public: ~CCharString(); void* p; };
static int g_strings = 0; static const void* g_string[8];
CCharString::~CCharString() { if (g_strings < 8) g_string[g_strings] = this; ++g_strings; }
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: Node* _M_node; void clear(); ~_List_base(); };
template <class T, class A = allocator<T> > class list { public: Node* _M_node; ~list(); };
}
typedef CGraphicBankManager::CGraphicDataBankInfo TInfo;
static void Cleared()
{
    CHECK(g_releases == 1 && g_released[0] == &g_banks[0]); CHECK(g_deletes == 1 && g_deleted[0] == &g_b[0] && g_b[1].RefCount == 1);
    CHECK(g_strings == 3 && g_string[0] == &g_n[0].handle && g_string[1] == &g_n[1].handle && g_string[2] == &g_n[2].handle);
    CHECK(g_freed[0] == &g_n[0] && g_freed[1] == &g_n[1] && g_freed[2] == &g_n[2]);
    CHECK(g_s.next == &g_s && g_s.prev == &g_s); CHECK(g_kept == 0);
}
int main()
{
    CHECK(sizeof(Node) == 0x40);
    Build();
    std::_List_base<TInfo, std::allocator<TInfo> >* list = (std::_List_base<TInfo, std::allocator<TInfo> >*)new char[4];
    list->_M_node = &g_s;
    list->clear();
    int frees = g_frees;
    CHECK(frees == 3); Cleared(); CHECK(list->_M_node == &g_s);
    list->clear(); frees = g_frees;                                  // an empty list
    CHECK(frees == 3 && g_strings == 3 && g_s.next == &g_s && g_s.prev == &g_s);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009f89b0_TEST PASS\n");
    return 0;
}
