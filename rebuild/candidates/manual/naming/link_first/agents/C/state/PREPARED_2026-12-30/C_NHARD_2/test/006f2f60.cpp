// Links the row's object: CombatDialogueManager's destructor. Expected in this order: the pointer at +0x10 is destroyed, the counted definition at +0xC loses one reference (the last one destroys it) and the pointer is cleared, the map at +0 gives its nodes and its header back.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; for (size_t i = 0; i < size; ++i) p[i] = (char)0xCD; return p;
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
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=??1CombatDialogueManager@@QAE@XZ")
struct Node { long Color; Node *Parent, *Left, *Right; long Value[4]; };
static char g_self[0x40]; static Node g_root; static long g_def[4]; static void* g_defTable[2]; static int g_step; static bool g_nodes, g_final;
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
extern "C" void __fastcall DropPointer(void* self) { CHECK(self == g_self + 0x10); CHECK(g_step++ == 0); }
static void __fastcall Destroy(void* self) { CHECK(self == g_def); CHECK(g_final); CHECK(At<void*>(g_self, 0xC) == g_def); CHECK(g_step++ == 1); }
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@KU?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Select1st@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@Z=@Erase@12")
extern "C" void __fastcall Erase(void* self, int, Node* node) { CHECK(self == g_self && node == &g_root); CHECK(g_nodes); CHECK(At<void*>(g_self, 0xC) == 0); CHECK(g_step == (g_final ? 2 : 1)); ++g_step; }
int main()
{
    int count, references; g_defTable[1] = (void*)Destroy;
    for (count = 0; count < 3; ++count) for (references = 0; references < 4; ++references) for (int header = 0; header < 2; ++header) {
        std::memset(g_self, 0x44, sizeof g_self); Node* h = 0; if (header) { h = (Node*)malloc(sizeof(Node)); h->Parent = &g_root; h->Left = h->Right = 0; h->Value[0] = 1; } if (!header && count) continue;
        At<Node*>(g_self, 0) = h; At<long>(g_self, 4) = count; At<void*>(g_self, 0xC) = references ? g_def : 0; g_def[0] = (long)g_defTable; g_def[1] = references;
        g_nodes = count != 0; g_final = references == 1; g_step = 0; g_frees = 0;
        Row(g_self);
        CHECK(g_step == 1 + (references == 1) + (count != 0)); CHECK(At<long>(g_self, 4) == 0); CHECK(At<long>(g_self, 0xC) == 0); CHECK(At<long>(g_self, 8) == 0x44444444); CHECK(g_frees == header); if (header && count) { Node* was = (Node*)g_last; CHECK(was->Parent == 0 && was->Left == h && was->Right == h); } if (references) CHECK(g_def[1] == references - 1);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006f2f60_TEST PASS\n");
    return 0;
}
