// Behaviour test for 0x0076D7B0: std::list<CIntelligentPointer<const CThing> >::remove(value)
// It links the row's own object. Expected from the code of Fable.exe: every node whose pointer names the same thing as the value is unlinked, its value destroyed through slot 0 with flags 0, and freed; the others stay in order.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* list, void* edx, const void* value);
#pragma comment(linker, "/alternatename:@Function@12=?remove@?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@$$CBVCThing@@@@@Z")
struct Node { Node* Next; Node* Previous; char Value[0x20]; }; static Node g_nodes[5]; static Node* g_list[2];
static int Index(void* p) { return (int)((char*)p - (char*)g_nodes) / (int)sizeof(Node); }
static void Note(const char* what, void* p) { char b[32]; sprintf(b, "%s%d", what, Index(p)); int o = (int)((char*)p - (char*)(g_nodes + Index(p))); if (o) sprintf(b + strlen(b), "+%x", o); strcat(g_log, b); strcat(g_log, " "); }
static void Make(int count) { memset(g_nodes, 0xAB, sizeof g_nodes); for (int i = 0; i <= count; ++i) { g_nodes[i].Next = g_nodes + (i == count ? 0 : i + 1); g_nodes[i].Previous = g_nodes + (i ? i - 1 : count); } g_list[0] = g_nodes; g_list[1] = (Node*)0x5A5A5A5A; }
static void* g_table[1]; static void* g_value[2]; static char g_things[3];
extern "C" void* __fastcall GetPItem(void** pointer) { CHECK(pointer[0] == g_table); return pointer[1]; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
static void* __fastcall Destroy(void* p, void*, unsigned int flags) { CHECK(!flags); Note("destroy", p); return p; }
extern "C" void __cdecl free(void* p) { if (!g_on) return; Note("free", p); memset(p, 0xDD, sizeof(Node)); }
int main()
{
    g_on = true;
    g_table[0] = (void*)Destroy; g_value[0] = g_table;
    for (int count = 0; count < 5; ++count) for (int mask = 0; mask < (1 << count); ++mask) for (int null = 0; null < 2; ++null) {
        Make(count); g_value[1] = null ? 0 : g_things; char want[256]; want[0] = 0; int i; for (i = 1; i <= count; ++i) { At<void*>(g_nodes + i, 8) = g_table; bool same = ((mask >> (i - 1)) & 1) != 0; At<void*>(g_nodes + i, 0xC) = same ? g_value[1] : g_things + 1; if (same) sprintf(want + strlen(want), "destroy%d+8 free%d ", i, i); }
        Function(g_list, 0, g_value); EXPECT(want); Node* at = g_nodes; for (i = 1; i <= count; ++i) if (!((mask >> (i - 1)) & 1)) { CHECK(at->Next == g_nodes + i && g_nodes[i].Previous == at); at = g_nodes + i; } CHECK(at->Next == g_nodes && g_nodes[0].Previous == at);
    }
    g_on = false;
    printf(g_fails ? "0076d7b0_TEST FAIL\n" : "0076d7b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
