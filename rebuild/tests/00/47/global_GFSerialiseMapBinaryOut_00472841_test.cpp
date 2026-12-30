// Behaviour test for 0x00472841: GFSerialiseMapBinaryOut<CCharString, long> -- the number of entries, then key and value of each
// Maps of 0 to 4 entries; the walk goes from the leftmost node to the head.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* stream, void* map);
#pragma comment(linker, "/alternatename:@Function@8=??$GFSerialiseMapBinaryOut@VCCharString@@JU?$less@J@std@@@@YIXAAVCDataOutputStream@@ABV?$map@JVCCharString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@3@@std@@@Z")
struct Node { long color; Node *parent, *left, *right; long key; long value[2]; };
static Node g_node[5]; static long g_stream; static int g_count, g_at;
static void Say(char kind, long value) { char text[24]; sprintf(text, "%c%ld", kind, value); Log(text); }
extern "C" void __fastcall Long(void* self, void*, long value) { CHECK(self == &g_stream); Say('n', value); }
extern "C" Node* __cdecl Next(Node* node) { return node == g_node + g_count ? g_node : node + 1; }
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@Long@12")
#pragma comment(linker, "/alternatename:?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z=_Next")
static void* g_local;
extern "C" void* __fastcall Construct(void* self) { g_local = self; Log("make"); return self; }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_local); Log("destroy"); }
extern "C" void __fastcall String(void* self, void*, const long* value) { CHECK(self == &g_stream); Say('v', *value); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@Construct@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z=@String@12")
int main()
{
    char* const level = Here();
    for (g_count = 0; g_count < 5; ++g_count) {
        char want[200]; int i; struct { Node* head; unsigned long count; } map = { g_node, g_count }; g_node[0].left = g_count ? g_node + 1 : g_node; g_node[0].right = g_node + g_count; g_node[0].parent = 0; sprintf(want, "make n%d ", g_count);
        for (i = 1; i <= g_count; ++i) { g_node[i].key = i * 100; g_node[i].value[0] = i * 7; sprintf(want + strlen(want), "n%d v%d ", i * 100, i * 7); }
        strcat(want, "destroy "); (Dirty(), Function(&g_stream, &map)); EXPECT(want);
    }
    CHECK(Here() == level);
    printf(g_fails ? "00472841_TEST FAIL\n" : "00472841_TEST PASS\n");
    return g_fails ? 1 : 0;
}
