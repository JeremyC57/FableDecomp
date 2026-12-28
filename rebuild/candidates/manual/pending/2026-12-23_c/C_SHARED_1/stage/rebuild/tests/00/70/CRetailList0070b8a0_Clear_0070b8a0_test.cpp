// Behaviour test for 0x0070B8A0: std::list<CAnimSet>, the clear of its base
// It links the row's own object. Expected from the code of Fable.exe: for each node, first to last: the second vector (+18) and then the first one (+C) free their memory if they have any, then the node is freed; the header is linked to itself.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?clear@?$_List_base@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@QAEXXZ")
struct Node { Node* Next; Node* Previous; char Value[0x20]; }; static Node g_nodes[5]; static Node* g_list[2];
static int Index(void* p) { return (int)((char*)p - (char*)g_nodes) / (int)sizeof(Node); }
static void Note(const char* what, void* p) { char b[32]; sprintf(b, "%s%d", what, Index(p)); int o = (int)((char*)p - (char*)(g_nodes + Index(p))); if (o) sprintf(b + strlen(b), "+%x", o); strcat(g_log, b); strcat(g_log, " "); }
static void Make(int count) { memset(g_nodes, 0xAB, sizeof g_nodes); for (int i = 0; i <= count; ++i) { g_nodes[i].Next = g_nodes + (i == count ? 0 : i + 1); g_nodes[i].Previous = g_nodes + (i ? i - 1 : count); } g_list[0] = g_nodes; g_list[1] = (Node*)0x5A5A5A5A; }
static char g_memory[5][2];
extern "C" void __cdecl free(void* p) { if (!g_on) return; if ((char*)p >= g_memory[0] && (char*)p < g_memory[5]) { char b[32]; sprintf(b, "memory%d ", (int)((char*)p - g_memory[0])); strcat(g_log, b); } else { Note("free", p); memset(p, 0xDD, sizeof(Node)); } }
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    for (int count = 0; count < 5; ++count) for (int have = 0; have < 4; ++have) {
        Make(count); char want[256]; want[0] = 0; for (int i = 1; i <= count; ++i) {
            for (int k = 0; k < 2; ++k) { char* m = (have >> k) & 1 ? g_memory[i] + k : 0; for (int j = 0; j < 3; ++j) At<char*>(g_nodes + i, (k ? 0x18 : 0xC) + 4 * j) = m; }
            if (have & 2) sprintf(want + strlen(want), "memory%d ", i * 2 + 1); if (have & 1) sprintf(want + strlen(want), "memory%d ", i * 2); sprintf(want + strlen(want), "free%d ", i); }
        Function(g_list); EXPECT(want); CHECK(g_list[0] == g_nodes && g_nodes[0].Next == g_nodes && g_nodes[0].Previous == g_nodes);
    }
    g_on = false;
    printf(g_fails ? "0070b8a0_TEST FAIL\n" : "0070b8a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
