// Behaviour test for 0x00593764: std::list<pair<CCharString, CCharString> >, the clear of its base
// It links the row's own object. Expected from the code of Fable.exe: each node loses its value and is freed, first to last; the header is linked to itself.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?clear@?$_List_base@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@QAEXXZ")
struct Node { Node* Next; Node* Previous; char Value[0x20]; }; static Node g_nodes[5]; static Node* g_list[2];
static int Index(void* p) { return (int)((char*)p - (char*)g_nodes) / (int)sizeof(Node); }
static void Note(const char* what, void* p) { char b[32]; sprintf(b, "%s%d", what, Index(p)); int o = (int)((char*)p - (char*)(g_nodes + Index(p))); if (o) sprintf(b + strlen(b), "+%x", o); strcat(g_log, b); strcat(g_log, " "); }
static void Make(int count) { memset(g_nodes, 0xAB, sizeof g_nodes); for (int i = 0; i <= count; ++i) { g_nodes[i].Next = g_nodes + (i == count ? 0 : i + 1); g_nodes[i].Previous = g_nodes + (i ? i - 1 : count); } g_list[0] = g_nodes; g_list[1] = (Node*)0x5A5A5A5A; }
extern "C" void __fastcall DestroyString(void* p) { Note("string", p); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DestroyString@4")
extern "C" void __cdecl free(void* p) { if (!g_on) return; Note("free", p); memset(p, 0xDD, sizeof(Node)); }
void __cdecl operator delete(void*) { CHECK(false); }
int main()
{
    g_on = true;
    for (int count = 0; count < 5; ++count) {
        Make(count); Function(g_list); char want[256]; want[0] = 0; for (int i = 1; i <= count; ++i) sprintf(want + strlen(want), "string%d+c string%d+8 free%d ", i, i, i); EXPECT(want);
        CHECK(g_list[0] == g_nodes && g_nodes[0].Next == g_nodes && g_nodes[0].Previous == g_nodes && g_list[1] == (Node*)0x5A5A5A5A);
    }
    g_on = false;
    printf(g_fails ? "00593764_TEST FAIL\n" : "00593764_TEST PASS\n");
    return g_fails ? 1 : 0;
}
