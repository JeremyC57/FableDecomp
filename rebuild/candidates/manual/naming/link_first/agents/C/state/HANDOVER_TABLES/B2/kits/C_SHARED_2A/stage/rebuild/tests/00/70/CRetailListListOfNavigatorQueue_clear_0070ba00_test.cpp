// Behaviour test for 0x0070BA00: std::_List_base<CAnimateThing::CDelayedAnimation>::clear()
// It links the row's own object. Expected from the code of Fable.exe: for each node, first to last: its own list is cleared (each set and node), the header node of that list goes, then the node. The header stays and points to itself.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096]; static bool g_on;                             // the C library frees memory of its own before and after the test
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Expect(const char* want, int line) { if (strcmp(g_log, want)) { ++g_fails; if (g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", line, g_log, want); } g_log[0] = 0; }
struct Block { char name[8]; int data[0x18]; bool gone; };
static Block g_block[200]; static int g_blocks;
static int* New(const char* name) { Block* b = &g_block[g_blocks++]; strcpy(b->name, name); memset(b->data, 0xAB, sizeof b->data); b->gone = false; return b->data; }
extern "C" void __cdecl free(void* p)
{
    if (!g_on) return;
    for (int i = 0; i < g_blocks; ++i) if (p == g_block[i].data) { CHECK(!g_block[i].gone); g_block[i].gone = true; memset(p, 0xDD, sizeof g_block[i].data); strcat(g_log, g_block[i].name); strcat(g_log, " "); return; }
    CHECK(!"memory that nobody gave");
}
static int g_object[0x40]; static bool g_delete;
void __cdecl operator delete(void* p) { CHECK(g_delete && p == g_object); strcat(g_log, "delete "); }
// CAnimSet: two vectors, at +4 and at +10h (three words each); have: bit 0 the first one has memory, bit 1 the second. want: the second one is freed first
static void MakeSet(int* set, int have, char* want, int id)
{
    for (int k = 0; k < 2; ++k) { char name[8]; sprintf(name, "%c%d", "ab"[k], id); int* m = (have >> k) & 1 ? New(name) : 0; for (int j = 0; j < 3; ++j) set[(k ? 4 : 1) + j] = m ? (int)(m + 2 * j) : 0; }
    if (have & 2) sprintf(want + strlen(want), "b%d ", id); if (have & 1) sprintf(want + strlen(want), "a%d ", id);
}
// list<CAnimSet>: a header node and one node (next, previous, set) for each element; want: what clear frees
static int* MakeList(int count, int have, char* want, int id)
{
    char name[8]; sprintf(name, "head%d", id); int* head = New(name); int* last = head;
    for (int i = 0; i < count; ++i) { sprintf(name, "n%d", id * 10 + i); int* node = New(name); last[0] = (int)node; node[1] = (int)last; last = node; MakeSet(node + 2, have, want, id * 10 + i); sprintf(want + strlen(want), "n%d ", id * 10 + i); }
    last[0] = (int)head; head[1] = (int)last; return head;
}
// list<CDelayedAnimation>: each node holds one list<CAnimSet>, a pointer to its header node
static int* MakeQueue(int count, int inner, int have, char* want)
{
    int* head = New("queue"); int* last = head;
    for (int i = 0; i < count; ++i) { char name[8]; sprintf(name, "q%d", i); int* node = New(name); last[0] = (int)node; node[1] = (int)last; last = node; node[2] = (int)MakeList(inner, have, want, i + 1); sprintf(want + strlen(want), "head%d q%d ", i + 1, i); }
    last[0] = (int)head; head[1] = (int)last; return head;
}
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CAnimSet@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CCompleteAnimation@CAnimateThing@@QAE@XZ=_Unused")
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?clear@?$_List_base@VCDelayedAnimation@CAnimateThing@@V?$allocator@VCDelayedAnimation@CAnimateThing@@@std@@@std@@QAEXXZ")
int main()
{
    g_on = true;
    for (int count = 0; count < 4; ++count) for (int inner = 0; inner < 3; ++inner) for (int have = 0; have < 4; ++have) { g_blocks = 0; char want[2048] = ""; int* head = MakeQueue(count, inner, have, want); g_object[0] = (int)head; g_object[1] = 77; Function(g_object); Expect(want, __LINE__); CHECK(g_object[1] == 77); CHECK(g_object[0] == (int)head && head[0] == (int)head && head[1] == (int)head); }
    g_on = false;
    printf(g_fails ? "0070ba00_TEST FAIL\n" : "0070ba00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
