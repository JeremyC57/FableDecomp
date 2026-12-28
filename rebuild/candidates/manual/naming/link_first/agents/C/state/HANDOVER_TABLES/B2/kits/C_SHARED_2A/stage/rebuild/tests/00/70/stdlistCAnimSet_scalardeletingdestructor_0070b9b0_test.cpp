// Behaviour test for 0x0070B9B0: the deleting destructor of CAnimateThing::CDelayedAnimation
// It links the row's own object. Expected from the code of Fable.exe: each element of the list frees its memory and its node, first to last, then the header node goes. The object itself is given back only when bit 0 of the flags is set; it is returned.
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
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CAnimSet@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CCompleteAnimation@CAnimateThing@@QAE@XZ=_Unused")
extern "C" void* __fastcall Function(void* object, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCDelayedAnimation@CAnimateThing@@QAEPAXI@Z")
int main()
{
    g_on = true;
    for (unsigned int flags = 0; flags < 6; ++flags) for (int count = 0; count < 4; ++count) { g_blocks = 0; char want[2048] = ""; g_object[0] = (int)MakeList(count, 3, want, 1); g_delete = (flags & 1) != 0; strcat(want, "head1 "); if (g_delete) strcat(want, "delete "); CHECK(Function(g_object, 0, flags) == g_object); Expect(want, __LINE__); }
    g_on = false;
    printf(g_fails ? "0070b9b0_TEST FAIL\n" : "0070b9b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
