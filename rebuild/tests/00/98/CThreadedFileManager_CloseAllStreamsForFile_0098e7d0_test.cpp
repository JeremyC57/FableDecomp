// Links the row's object: CThreadedFileManager::CloseAllStreamsForFile(file). Expected: every object of the file is taken out and deleted with its buffer. One that is being read is waited for (the lock let go, the loader woken, a pause); one that still waits leaves the waiting list of its device and priority, and its owner hears "not read" without the lock. The objects of other files stay.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees; static bool g_full;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_full) return 0; int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; std::memset(p, 0xCD, 256 * need); return p;
    }
    std::exit(3); return 0;
}
static int Find(const void* p) { int at = (int)((const char*)p - g_arena); return at >= 0 && at < 4096 * 256 && at % 256 == 0 && g_slots[at / 256] > 0 ? at / 256 : -1; }
static bool Live(const void* p) { return Find(p) >= 0; }
static size_t Size(const void* p) { int i = Find(p); return i < 0 ? 0 : g_sizes[i]; }
extern "C" void __cdecl free(void* p)
{
    if (!p) return; int i = Find(p), k; CHECK(i >= 0); if (i < 0) return; std::memcpy(g_last, p, 256); int slots = g_slots[i]; for (k = 0; k < slots; ++k) g_slots[i + k] = 0; ++g_frees; std::memset(p, 0xDD, 256 * slots);
}
void* __cdecl operator new(size_t size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
void* __cdecl operator new[](size_t size) { return malloc(size); }
void __cdecl operator delete[](void* p) { free(p); }
static int LiveBlocks() { int n = 0; for (int i = 0; i < 4096; ++i) n += g_slots[i] > 0; return n; }
static void Reset() { g_mallocs = g_frees = 0; }
typedef struct { void* Debug; long LockCount, RecursionCount; void* Owner; void* Semaphore; unsigned long Spin; } Section;                            // the real KERNEL32 is linked: the lock, the event and the pause are real
extern "C" { __declspec(dllimport) void __stdcall InitializeCriticalSection(void*); __declspec(dllimport) void __stdcall EnterCriticalSection(void*); __declspec(dllimport) void __stdcall LeaveCriticalSection(void*); __declspec(dllimport) void* __stdcall CreateThread(void*, unsigned long, unsigned long (__stdcall*)(void*), void*, unsigned long, unsigned long*); __declspec(dllimport) void* __stdcall GlobalFree(void*); __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*); __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long); __declspec(dllimport) unsigned long __stdcall QueueUserAPC(void (__stdcall*)(unsigned long), void*, unsigned long); __declspec(dllimport) void* __stdcall GetCurrentThread(); __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int, unsigned long); __declspec(dllimport) unsigned int __stdcall GlobalFlags(void*); }
struct Node { long Color; Node *Parent, *Left, *Right; unsigned long Uid; char* Object; }; struct Tree { Node* Header; long Count; };
static char g_manager[0x180]; extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
static bool Locked() { return At<Section>(g_manager, 0x14C).Owner == (void*)GetCurrentThreadId(); }
static bool Free() { return !Locked(); }
static char g_files[3][0x20]; static Node g_nodes[8], g_header, g_pending[8], g_waiting[14]; static int g_skew, g_count, g_told, g_removed, g_step; static char* g_objects[8]; static bool g_takes; static int g_state[8];                             // the state of each object, kept here as well
static Node** g_list; static int Skew(int n) { return g_skew == 0 ? n / 2 : g_skew == 1 ? 0 : g_skew == 2 ? n - 1 : (n * 7 + 3) % n; }
static Node* Build(int first, int last, Node* up) { if (first >= last) return 0; int m = first + Skew(last - first); Node* n = g_list[m]; n->Color = 1; n->Parent = up; n->Left = Build(first, m, n); n->Right = Build(m + 1, last, n); return n; }
static void Tie(Tree& t, Node** list, int n) { Node* h = t.Header; g_list = list; h->Parent = Build(0, n, h); h->Left = n ? list[0] : h; h->Right = n ? list[n - 1] : h; t.Count = n; }
static Tree& All() { return At<Tree>(g_manager, 0x13C); } static Tree& Waiting(int k) { return At<Tree>(g_manager, 4 + 16 * k); } static Node*& Cursor(int k) { return At<Node*>(g_manager, 16 + 16 * k); }
static int Collect(Node* n, Node** list, int k) { if (!n) return k; k = Collect(n->Left, list, k); list[k++] = n; return Collect(n->Right, list, k); }
static void Drop(Tree& t, Node* node) { Node* list[8]; int n = Collect(t.Header->Parent, list, 0), i, k = 0; for (i = 0; i < n; ++i) if (list[i] != node) list[k++] = list[i]; CHECK(k == n - 1); long count = t.Count; Tie(t, list, k); t.Count = count; }
static int Queue(const char* o) { return At<int>(At<char*>((void*)o, 0x28), 4) * 7 + At<int>((void*)o, 0x14); }
static int Bound(void* self, char* key, bool upper) { Node* list[8]; Tree& t = *(Tree*)self; int n = Collect(t.Header->Parent, list, 0), i; CHECK(Locked() && self == &Waiting(Queue(key))); for (i = 0; i < n; ++i) if (list[i]->Object == key) return i + upper; CHECK(false); return 0; }
static void* Place(void* self, int at) { Node* list[8]; Tree& t = *(Tree*)self; return at < Collect(t.Header->Parent, list, 0) ? list[at] : t.Header; }
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@2@ABVCPendingObjectSortKey@CThreadedFileManager@@@Z=@Lower@12")
extern "C" void* __fastcall Lower(void* self, int, char** key) { return Place(self, Bound(self, *key, false)); }
#pragma comment(linker, "/alternatename:?_M_upper_bound@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@2@ABVCPendingObjectSortKey@CThreadedFileManager@@@Z=@Upper@12")
extern "C" void* __fastcall Upper(void* self, int, char** key) { return Place(self, Bound(self, *key, true)); }
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@2@@2@0@Z=@EraseWaiting@16")
extern "C" void __fastcall EraseWaiting(void* self, int, Node* first, void* last) { Tree& t = *(Tree*)self; Node* list[8]; int n = Collect(t.Header->Parent, list, 0), i; for (i = 0; i < n && list[i] != first; ++i) ; CHECK(i < n && last == (i + 1 < n ? list[i + 1] : t.Header)); ++g_removed; Drop(t, first); --t.Count; }
#pragma comment(linker, "/alternatename:?_Rebalance_for_erase@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@AAPAU32@11@Z=_Unlink")
extern "C" Node* __cdecl Unlink(Node* node, Node*& root, Node*& first, Node*& last) { int now = g_state[node - g_nodes]; CHECK(now == 0 || now == 4); CHECK(Locked() && At<int>(g_manager, 0x16C) == 6 && &root == &g_header.Parent && &first == &g_header.Left && &last == &g_header.Right); Drop(All(), node); Node* back = (Node*)malloc(sizeof(Node)); return node == &g_nodes[g_step % 8] ? (free(back), (Node*)0) : back; }
static void Vanish(int i) { Drop(All(), &g_nodes[i]); --All().Count; free(g_objects[i]); g_objects[i] = 0; }             // another thread takes the object out
static int Reading() { for (int i = 0; i < g_count; ++i) if (g_objects[i] && Live(g_objects[i]) && At<char*>(g_objects[i], 0x28) == g_files[0] && At<int>(g_objects[i], 0x1C) >= 1 && At<int>(g_objects[i], 0x1C) <= 3) return i; return -1; }
static bool g_goes[8]; static int g_waits[8];
static bool g_alerted; static int g_early, g_late;
static bool Held() { return At<int>(g_manager, 0x16C) == 6; }                                                             // the function keeps the loader from starting new reads
extern "C" void __stdcall Pause(unsigned long) { CHECK(Free()); g_alerted = true; }                                            // runs only in a pause that is open to calls of the system
static void Forget(int i) { void* buffer = At<void*>(g_objects[i], 0x20); if (buffer) GlobalFree(buffer); Vanish(i); }
// The loader: each time it is woken it goes on with the object that is being read; at the end that is finished, or gone.
extern "C" unsigned long __stdcall Loader(void*)
{
    for (int woken = 0;;) {
        unsigned long late = WaitForSingleObject(At<void*>(g_manager, 0x164), 2000); EnterCriticalSection(g_manager + 0x14C); int i = Reading();
        // An event of the round before may wake this thread before the function has begun: the counter is 5 then, and nothing is to do. It must not stay so.
        int held = At<int>(g_manager, 0x16C); if (i >= 0 && held == 5) { CHECK(++g_early < 5000); i = -1; }
        if (i >= 0) { CHECK(held == 6); g_early = 0; g_late = late ? g_late + 1 : 0; CHECK(g_late < 4); if (++woken > 2000) { CHECK(g_alerted); g_alerted = true; } if (g_alerted || late) { woken = 0; if (--g_waits[i] <= 0) { if (g_goes[i]) Forget(i); else At<int>(g_objects[i], 0x1C) = g_state[i] = 4; } } }
        LeaveCriticalSection(g_manager + 0x14C);
    }
}
struct Owner { void** Table; int Object; }; static Owner g_owners[8];
extern "C" void __fastcall Told(Owner* self, int, bool read) { ++g_told; CHECK(!read && Free() && Held() && g_objects[self->Object] && At<void*>(g_objects[self->Object], 0xC) == self); CHECK(At<int>(g_objects[self->Object], 0x1C) == 0); int o = self->Object; EnterCriticalSection(g_manager + 0x14C); if (g_goes[o]) Forget(o); LeaveCriticalSection(g_manager + 0x14C); }
static void* g_table[3] = { 0, 0, (void*)Told };
static int g_next = 7; static int Next(int limit) { g_next = g_next * 1103 + 12345 & 0x7FFFFFF; return (g_next >> 7) % limit; }
extern "C" void __fastcall Row(void* self, int, void* file);
#pragma comment(linker, "/alternatename:@Row@12=?CloseAllStreamsForFile@CThreadedFileManager@@QAEXPAVCThreadedFile@@@Z")
int main()
{
    int round, i, k, start = LiveBlocks(); std::memset(g_manager, 0, sizeof g_manager); InitializeCriticalSection(g_manager + 0x14C); At<void*>(g_manager, 0x164) = CreateEventA(0, 0, 0, 0); All().Header = &g_header; for (k = 0; k < 14; ++k) Waiting(k).Header = &g_waiting[k];
    for (i = 0; i < 3; ++i) { At<int>(g_files[i], 4) = i & 1; At<int>(g_files[i], 0x14) = 5 + i / 2; } for (i = 0; i < 8; ++i) { g_owners[i].Table = g_table; g_owners[i].Object = i; }
    CreateThread(0, 0, Loader, 0, 0, 0);
    for (round = 0; round < 1500; ++round) {
        EnterCriticalSection(g_manager + 0x14C);
        g_count = round % 9; if (g_count > 8) g_count = 8; g_skew = Next(4); g_step = round; Node* all[8]; Node* wait[14][8]; int waits[14]; void* buffers[8]; int told = 0, removed = 0, gone = 0; bool mine[8]; std::memset(waits, 0, sizeof waits);
        for (i = 0; i < g_count; ++i) {
            char* o = g_objects[i] = (char*)malloc(0x40); int status = Next(5); At<unsigned long>(o, 4) = 0x7FFFFFFCu + i; At<char*>(o, 0x28) = g_files[Next(2) ? 0 : 1 + Next(2)]; At<int>(o, 0x14) = Next(7) & 6; At<int>(o, 0x1C) = g_state[i] = status; At<Owner*>(o, 0xC) = Next(2) ? &g_owners[i] : 0; At<void*>(o, 0x20) = buffers[i] = Next(2) ? GlobalAlloc(2, 16) : 0;
            g_nodes[i].Uid = 0x7FFFFFFCu + i; g_nodes[i].Object = o; all[i] = &g_nodes[i]; g_goes[i] = Next(4) == 0; g_waits[i] = 1 + Next(3); mine[i] = At<char*>(o, 0x28) == g_files[0];
            if (status == 0) { int q = Queue(o); g_pending[i].Object = o; g_pending[i].Uid = (unsigned long)o; wait[q][waits[q]++] = &g_pending[i]; }
            if (mine[i]) { ++gone; if (status == 0) { ++removed; told += At<void*>(o, 0xC) != 0; } }
        }
        Tie(All(), all, g_count); Node* next[14];
        for (k = 0; k < 14; ++k) {                                   // the cursor of a waiting list moves on when its object leaves
            for (i = 1; i < waits[k]; ++i) for (int j = i; j > 0; --j) { char *a = wait[k][j - 1]->Object, *b = wait[k][j]->Object; int x = At<int>(At<char*>(a, 0x28), 0x14), y = At<int>(At<char*>(b, 0x28), 0x14); if (y < x) { Node* t = wait[k][j]; wait[k][j] = wait[k][j - 1]; wait[k][j - 1] = t; } }
            Tie(Waiting(k), wait[k], waits[k]); int c = Next(waits[k] + 1); Cursor(k) = c < waits[k] ? wait[k][c] : &g_waiting[k]; for (; c < waits[k] && At<char*>(wait[k][c]->Object, 0x28) == g_files[0]; ++c) ; next[k] = c < waits[k] ? wait[k][c] : &g_waiting[k];
        }
        At<int>(g_manager, 0x16C) = 5; g_told = g_removed = 0; g_alerted = false; if (Reading() >= 0) QueueUserAPC(Pause, GetCurrentThread(), 0);
        LeaveCriticalSection(g_manager + 0x14C); Row(g_manager, 0, g_files[0]); CHECK(Free()); EnterCriticalSection(g_manager + 0x14C);
        CHECK(At<int>(g_manager, 0x16C) == 5); CHECK(g_told == told); CHECK(g_removed == removed); CHECK(All().Count == g_count - gone); Node* left[8]; CHECK(Collect(g_header.Parent, left, 0) == g_count - gone);
        for (k = 0; k < 14; ++k) { CHECK(Cursor(k) == next[k]); int stay = 0; for (i = 0; i < waits[k]; ++i) { int o = wait[k][i] - g_pending; stay += !mine[o]; } CHECK(Waiting(k).Count == stay); }
        for (i = 0; i < g_count; ++i) { CHECK(Live(g_objects[i]) == !mine[i]); if (buffers[i]) { CHECK((GlobalFlags(buffers[i]) == 0x8000) == mine[i]); if (!mine[i]) GlobalFree(buffers[i]); } if (!mine[i]) free(g_objects[i]); }
        CHECK(LiveBlocks() == start); LeaveCriticalSection(g_manager + 0x14C);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0098e7d0_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
