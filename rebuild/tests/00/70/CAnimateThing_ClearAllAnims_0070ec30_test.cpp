// Behaviour test for 0x0070EC30: CAnimateThing::ClearAllAnims()
// It links the row's own object. Expected from the code of Fable.exe: CAnimSet::Clear for the main set, then the lists at +54h and +58h and the queue at +60h are cleared; the queue gets three elements with an empty list each; at last the list at +64h is cleared. Header nodes stay.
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
static int g_made;
static double g_library[0x2000]; static unsigned int g_used;                               // the C library asks for memory of its own before and after the test
extern "C" void* __cdecl malloc(unsigned int size) { if (!g_on) { void* p = g_library + g_used; g_used += (size + 7) / 8 + 1; CHECK(g_used < 0x2000); return p; } char name[8]; sprintf(name, "new%d", g_made++); CHECK(size == 12 || size == 0x5C); return New(name); }
extern "C" void __fastcall Clear(void* set) { CHECK(set == g_object && !g_log[0]); strcat(g_log, "Clear "); }
#pragma comment(linker, "/alternatename:?Clear@CAnimSet@@QAEXXZ=@Clear@4")
extern "C" void __fastcall Copy(void*, void*, const void*) { CHECK(!"no set is copied"); }
#pragma comment(linker, "/alternatename:??0CAnimSet@@QAE@ABV0@@Z=@Copy@12")
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?ClearAllAnims@CAnimateThing@@QAEXXZ")
int main()
{
    g_on = true;
    for (int a = 0; a < 3; ++a) for (int q = 0; q < 6; ++q) for (int have = 0; have < 4; ++have) {
        g_blocks = 0; char want[2048] = ""; strcpy(want, "Clear "); g_made = 0; memset(g_object, 0x5A, sizeof g_object); int* one = MakeList(a, have, want, 7); int* two = MakeList(2 - a, 3 - have, want, 8); int* queue = MakeQueue(q, a, have, want); char late[1024] = ""; int* own = MakeList(a, have, late, 9);
        g_object[0x15] = (int)one; g_object[0x16] = (int)two; g_object[0x18] = (int)queue; g_object[0x19] = (int)own; int copy[0x40]; memcpy(copy, g_object, sizeof copy);
        Function(g_object); CHECK(!memcmp(g_object, copy, sizeof copy)); CHECK(!strncmp(g_log, want, strlen(want))); CHECK(strlen(g_log) >= strlen(late) && !strcmp(g_log + strlen(g_log) - strlen(late), late)); g_log[0] = 0;
        int* heads[] = { one, two, own }; for (int i = 0; i < 3; ++i) CHECK(heads[i][0] == (int)heads[i] && heads[i][1] == (int)heads[i]);
        int* last = queue; int n = 0; for (int* p = (int*)queue[0]; p != queue && n < 9; last = p, p = (int*)p[0], ++n) { int* inner = (int*)p[2]; CHECK(p[1] == (int)last && inner[0] == (int)inner && inner[1] == (int)inner); } CHECK(n == 3 && queue[1] == (int)last);
        int live = 0; for (int i = 0; i < g_blocks; ++i) live += !g_block[i].gone; CHECK(live == 4 + 6 && g_made == 9);
    }
    g_on = false;
    printf(g_fails ? "0070ec30_TEST FAIL\n" : "0070ec30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
