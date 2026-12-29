// Behaviour test for 0x00660195: std::list<CCountedPointer<CVillageTaskPickCrops> >::erase(iterator)
// The node leaves the chain, its counted pointer is released, the node is freed, the next one comes back; first, middle, last and only node.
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

extern "C" Node** __fastcall Function(Node** list, void*, Node** result, Node* position);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@2@U32@@Z")
extern "C" void __cdecl free(void* p) { if (!g_on) return; LogI("free", IndexOf((Node*)p)); }
extern "C" void __fastcall Release(Counted* c) { CHECK(c->Block && c->Block->Data == c->Data); LogI("release", ((Task*)c->Data)->Index); --c->Block->Count; c->Data = 0; c->Block = 0; }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskPickCrops@@@@QAEXXZ=@Release@4")
int main()
{
    Node* list = &g_head;
    for (int n = 1; n <= 4; ++n) for (int at = 0; at < n; ++at) {
        Build(n); Node* next = 0; char expect[60]; sprintf(expect, "release%d free%d ", at, at); Poison();
        CHECK(Function(&list, 0, &next, &g_node[at]) == &next); EXPECT(expect); CHECK(next == (at + 1 < n ? &g_node[at + 1] : &g_head) && list == &g_head);
        Node* p = &g_head; for (int k = 0; k < n; ++k) if (k != at) { CHECK(p->Next == &g_node[k] && g_node[k].Prev == p && g_info[k].Count == 7); p = &g_node[k]; }
        CHECK(p->Next == &g_head && g_head.Prev == p && g_info[at].Count == 6);
    }
    printf(g_fails ? "00660195_TEST FAIL\n" : "00660195_TEST PASS\n");
    return g_fails ? 1 : 0;
}
