// Behaviour test of 0x0053CEF6, std::vector<std::map<unsigned long, NUISystem::CUIState> >::_M_insert_overflow(position, x, const __false_type&, fill_len, atend), run on the row's own object.
// Expected from the code of Fable.exe: a new block for size + max(size, fill_len) maps of 12 bytes; into it, in this order, a copy of each map before the position, fill_len copies of x and, unless atend,
// a copy of each map from the position on, all by the copy constructor of map (0x0053CB9B), which is never called for address 0. Then _M_clear on the old contents, and the three pointers of the new block.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
struct Map { long Header; long Count; long Compare; };
struct Maps { Map* First; Map* Last; Map* End; };
extern "C" void __fastcall InsertOverflow(Maps* self, int, Map* position, const Map* x, const void* tag, unsigned int count, bool atend);
#pragma comment(linker, "/alternatename:@InsertOverflow@28=?_M_insert_overflow@?$vector@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@V?$allocator@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@2@@std@@IAEXPAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@2@ABV32@ABU__false_type@2@I_N@Z")
static Map g_old[8], g_new[24]; static Maps g_vectors[3]; static Maps* const g_self = &g_vectors[1]; static int g_made, g_allocated, g_cleared; static unsigned int g_wanted; static bool g_none; static Maps g_was;
extern "C" void __fastcall CopyMap(Map* self, int, const Map* other) { CHECK(self && self >= g_new && self < g_new + 24 && self->Compare == 0x5B5B5B5B && !g_cleared); self->Header = other->Header; self->Count = other->Count; self->Compare = ++g_made; }
#pragma comment(linker, "/alternatename:??0?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE@ABV01@@Z=@CopyMap@12")
extern "C" Map* __fastcall Allocate(Map** self, int, unsigned int count, const void* hint) { CHECK(self == &g_self->End && !hint && !g_made && !g_cleared); g_wanted = count; ++g_allocated; return g_none ? 0 : g_new + 1; }
#pragma comment(linker, "/alternatename:?allocate@?$allocator@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@std@@QAEPAV?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@2@IPBX@Z=@Allocate@16")
extern "C" void __fastcall Clear(Maps* self) { CHECK(self == g_self && !memcmp(self, &g_was, sizeof g_was)); ++g_cleared; self->First = self->Last = self->End = (Map*)0x1230; }
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@V?$allocator@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@2@@std@@IAEXXZ=@Clear@4")
static void Run(int size, int at, int count, bool atend)
{
    int i; for (i = 0; i < 8; ++i) { g_old[i].Header = 100 + i; g_old[i].Count = 200 + i; g_old[i].Compare = 0; } memset(g_new, 0x5B, sizeof g_new); memset(g_vectors, 0x5A, sizeof g_vectors);
    Map x = { 7, 8, 9 }; Map* block = g_none ? 0 : g_new + 1; g_self->First = g_none ? 0 : g_old; g_self->Last = g_self->First + size; g_self->End = g_self->First + size + 1; g_was = *g_self; g_made = g_allocated = g_cleared = 0; int total = size + (size > count ? size : count);
    char tag = 0; char* level = (char*)_alloca(16); InsertOverflow(g_self, 0, g_self->First + at, &x, &tag, count, atend); CHECK(level - (char*)_alloca(16) == 16);
    int filled = at + count + (atend ? 0 : size - at); CHECK(g_allocated == 1 && g_cleared == 1 && g_wanted == (unsigned int)total && g_made == (g_none ? 0 : filled));
    CHECK(g_self->First == block && g_self->Last == block + filled && g_self->End == block + total); for (i = 0; i < 3; ++i) CHECK(((long*)&g_vectors[0])[i] == 0x5A5A5A5A && ((long*)&g_vectors[2])[i] == 0x5A5A5A5A);
    if (!g_none) for (i = -1; i < 20; ++i) { long want = i < 0 || i >= filled ? 0x5B5B5B5B : i < at ? 100 + i : i < at + count ? 7 : 100 + i - count; CHECK(g_new[1 + i].Header == want && g_new[1 + i].Count == (want == 7 ? 8 : want == 0x5B5B5B5B ? want : want + 100) && (want == 0x5B5B5B5B || g_new[1 + i].Compare == i + 1)); }
}
int main()
{
    for (int size = 0; size < 6; ++size) for (int at = 0; at <= size; ++at) for (int count = 0; count < 8; ++count) { Run(size, at, count, false); Run(size, at, count, true); }
    g_none = true; Run(0, 0, 1, false); Run(0, 0, 1, true);   // no memory: nothing is built at address 0
    printf(g_fails ? "0053cef6_TEST FAIL\n" : "0053cef6_TEST PASS\n"); return g_fails ? 1 : 0;
}
