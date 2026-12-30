// Links the row's object: the destructor of the tree of map<unsigned long, TSpeechGroupInfo>: the nodes go back from the root on, then the header.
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
#pragma comment(linker, "/alternatename:@Row@4=??1?$_Rb_tree@KU?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Select1st@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@QAE@XZ")
struct Node { long Color; Node *Parent, *Left, *Right; long Value[4]; };
static Node* g_root; static void* g_self; static int g_erased;
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@KU?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Select1st@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@Z=@Erase@12")
extern "C" void __fastcall Erase(void* self, int, Node* node) { CHECK(self == g_self && node == g_root); ++g_erased; }
struct Map { Node* Header; long Count; long Rest; };
int main()
{
    Map map; static Node nodes[3]; long count;
    for (count = 0; count < 4; ++count) {
        Node* header = (Node*)malloc(sizeof(Node)); std::memset(header, 0x33, sizeof(Node)); header->Parent = g_root = &nodes[1]; header->Left = &nodes[0]; header->Right = &nodes[2];
        map.Header = header; map.Count = count; map.Rest = 0x77; g_self = &map; g_erased = 0;
        g_frees = 0; Row(&map);
        CHECK(g_erased == (count != 0)); CHECK(map.Count == 0); CHECK(map.Rest == 0x77); CHECK(g_frees == 1); CHECK(!Live(header));
        Node* was = (Node*)g_last; if (count) { CHECK(was->Parent == 0 && was->Left == header && was->Right == header && was->Color == 0x33333333); CHECK(was->Value[0] == 0x33333333); }     // the header was made empty first
    }
    map.Header = 0; map.Count = 0; g_erased = g_frees = 0; Row(&map); CHECK(g_erased == 0 && g_frees == 0);          // an emptied map
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006f19a0_TEST PASS\n");
    return 0;
}
