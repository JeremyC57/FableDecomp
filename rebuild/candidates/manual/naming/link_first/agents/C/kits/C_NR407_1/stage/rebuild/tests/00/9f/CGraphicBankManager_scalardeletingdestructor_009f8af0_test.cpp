// Behaviour test for 0x009F8AF0 CGraphicBankManager's scalar deleting destructor, linked with the row's object and called through slot 0 of the class table
// that the destructor 0x009F86C0 sets: the destructor runs, then operator delete when bit 0 of the argument is set; the object's address comes back.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
struct Node { Node* next; Node* prev; long init[11]; long handle; void* data; Block* info; };        // the 0x38 bytes of CGraphicDataBankInfo behind two links
static int g_deletes = 0, g_frees = 0, g_releases = 0; static void *g_deleted[8], *g_freed[8], *g_released[8];
void operator delete(void* p) { if (g_deletes < 8) g_deleted[g_deletes] = p; ++g_deletes; }

static void __fastcall Release(void* p) { if (g_releases < 8) g_released[g_releases] = p; ++g_releases; }
static Node g_s, g_n[3]; static Block g_b[2]; static int g_banks[2];
extern "C" void __cdecl free(void* p) { if (g_frees < 8) g_freed[g_frees] = p; ++g_frees; }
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
class CBaseClassNonCopyable { protected: virtual ~CBaseClassNonCopyable(); };
class CGraphicBankManager { public: class CGraphicDataBankInfo; virtual ~CGraphicBankManager(); };
class CGraphicDataBank;
template <class T> class CCountedPointer { public: static void __fastcall DeleteData(void* data); };
template <> void __fastcall CCountedPointer<CGraphicDataBank>::DeleteData(void*) { ++g_bad; }           // 0x00419036: only its address may be used
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: Node* _M_node; void clear(); };
}
typedef CGraphicBankManager::CGraphicDataBankInfo TInfo;
struct CObject { void* table; Node* list; };
static int g_clears = 0, g_bases = 0, g_releasesAtClear = 0, g_freesAtBase = 0; static const void *g_clear = 0, *g_base = 0; static void** g_table = 0; static CObject g_object;
namespace std {
template <class T, class A> void _List_base<T, A>::clear() { ++g_clears; g_clear = this; g_releasesAtClear = g_releases; g_table = (void**)g_object.table; }
template void _List_base<TInfo, allocator<TInfo> >::clear();                    // 0x009F89B0
}
CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++g_bases; g_base = this; g_freesAtBase = g_frees; }
typedef void* (__fastcall* TDeleting)(void* self, int, unsigned int flags);
static void Empty() { Build(); g_s.next = g_s.prev = &g_s; g_object.table = 0; g_object.list = &g_s; g_bases = g_clears = 0; }
int main()
{
    Empty();
    ((CGraphicBankManager*)&g_object)->CGraphicBankManager::~CGraphicBankManager();
    CHECK(g_table != 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    TDeleting deleting = (TDeleting)g_table[0];
    Empty();
    CHECK(deleting(&g_object, 0, 0) == &g_object); CHECK(g_bases == 1 && g_base == &g_object && g_clears == 1 && g_deletes == 0);
    Empty();
    CHECK(deleting(&g_object, 0, 1) == &g_object); CHECK(g_bases == 1 && g_base == &g_object && g_deletes == 1 && g_deleted[0] == &g_object);
    Empty();
    CHECK(deleting(&g_object, 0, 6) == &g_object); CHECK(g_bases == 1 && g_deletes == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009f8af0_TEST PASS\n");
    return 0;
}
