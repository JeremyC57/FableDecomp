// Behaviour test for 0x006602F0: std::list<CCountedPointer<CVillageTaskSecuritySweep> >::remove_if(CIsTask)
// Every task is converted, compared and released; each node that holds the wanted one is erased, also two in a row and the last.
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

extern "C" void __fastcall Function(Node** list, void*, void* pred);
#pragma comment(linker, "/alternatename:@Function@12=??$remove_if@VCIsTask@@@?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAEXVCIsTask@@@Z")
extern "C" void __fastcall Release(Counted* c) { CHECK(c->Block && c->Block->Data == c->Data); LogI("release", ((Task*)c->Data)->Index); --c->Block->Count; c->Data = 0; c->Block = 0; }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskBase@@@@QAEXXZ=@Release@4")
extern "C" Node** __fastcall Erase(Node** list, void*, Node** result, Node* at) { CHECK(*list == &g_head); LogI("erase", IndexOf(at)); at->Prev->Next = at->Next; at->Next->Prev = at->Prev; *result = at->Next; at->Next = at->Prev = 0; return result; }
#pragma comment(linker, "/alternatename:?erase@?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@2@U32@@Z=@Erase@16")
int main()
{
    Node* list = &g_head;
    for (int n = 0; n <= 4; ++n) for (int mask = 0; mask < 1 << n; ++mask) {
        Build(n); char expect[200] = ""; int left = 0;
        for (int k = 0; k < n; ++k) { int same = mask >> k & 1; if (same) { g_node[k].Task.Data = &g_task[0]; g_node[k].Task.Block = &g_info[0]; } else { g_node[k].Task.Data = &g_task[1]; g_node[k].Task.Block = &g_info[1]; ++left; }
            sprintf(expect + strlen(expect), same ? "release0 erase%d " : "release1 ", k); }
        Poison(); Function(&list, 0, &g_task[0]); EXPECT(expect); Counts();
        Node* p = &g_head; for (int j = 0; j < left; ++j) { p = p->Next; CHECK(p->Task.Data == &g_task[1]); } CHECK(p->Next == &g_head && g_head.Prev == p);
    }
    printf(g_fails ? "006602f0_TEST FAIL\n" : "006602f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
