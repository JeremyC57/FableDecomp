// Behaviour test for 0x0065FECB: std::_List_base<CCountedPointer<CVillageTaskPickCrops> >::clear()
// Every node is released and freed in the order of the list; the head is linked to itself.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Info { long Count; void (__fastcall* Delete)(void*); void* Data; };
struct Counted { void* Data; Info* Block; };
struct Node { Node* Next; Node* Prev; Counted Task; };
struct Task { void** Table; long Refs; int Index; };
static Task g_task[4]; static Info g_info[4]; static Node g_head, g_node[4]; static int g_converted;
static int IndexOf(Node* n) { for (int i = 0; i < 4; ++i) if (n == &g_node[i]) return i; return n == &g_head ? 9 : -1; }
static void LogI(const char* what, int i) { char b[40]; sprintf(b, "%s%d", what, i); Log(b); }
static void Build(int n)                                                                                       // the list of n tasks, each held once by its node
{
    g_head.Next = g_head.Prev = &g_head; g_head.Task.Data = (void*)0x11; g_head.Task.Block = 0;
    for (int i = 0; i < 4; ++i) { g_task[i].Index = i; g_info[i].Count = 7; g_info[i].Data = &g_task[i]; g_node[i].Task.Data = &g_task[i]; g_node[i].Task.Block = &g_info[i]; g_node[i].Next = g_node[i].Prev = 0; }
    for (int k = 0; k < n; ++k) { Node* p = g_head.Prev; g_node[k].Prev = p; g_node[k].Next = &g_head; p->Next = &g_node[k]; g_head.Prev = &g_node[k]; }
}
static void Counts() { for (int i = 0; i < 4; ++i) CHECK(g_info[i].Count == 7); }                              // every conversion was released

extern "C" void __fastcall Function(Node** list);
#pragma comment(linker, "/alternatename:@Function@4=?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAEXXZ")
extern "C" void __cdecl free(void* p) { if (!g_on) return; int i = IndexOf((Node*)p); LogI("free", i); if (i >= 0 && i < 4) g_node[i].Next = g_node[i].Prev = 0; }
extern "C" void __fastcall Release(Counted* c) { CHECK(c->Block && c->Block->Data == c->Data); LogI("release", ((Task*)c->Data)->Index); --c->Block->Count; c->Data = 0; c->Block = 0; }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskPickCrops@@@@QAEXXZ=@Release@4")
int main()
{
    Node* list = &g_head;
    for (int n = 0; n <= 4; ++n) {
        Build(n); char expect[200] = ""; for (int k = 0; k < n; ++k) sprintf(expect + strlen(expect), "release%d free%d ", k, k);
        Poison(); Function(&list); EXPECT(expect); CHECK(g_head.Next == &g_head && g_head.Prev == &g_head && list == &g_head); for (int j = 0; j < 4; ++j) CHECK(g_info[j].Count == (j < n ? 6 : 7));
    }
    printf(g_fails ? "0065fecb_TEST FAIL\n" : "0065fecb_TEST PASS\n");
    return g_fails ? 1 : 0;
}
