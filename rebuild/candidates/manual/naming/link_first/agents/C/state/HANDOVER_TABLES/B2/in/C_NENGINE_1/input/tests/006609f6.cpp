// Behaviour test for 0x006609F6: CTCVillage::RemoveThingFromTaskList<CVillageTaskSecuritySweep>
// Every task is asked through a converted copy that is released before the answer counts; involved ones drop the thing, and those that ask for it are erased. All answers for lists of none to four tasks.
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

extern "C" void __fastcall Function(void* self, void*, void* thing, Node** tasks);
#pragma comment(linker, "/alternatename:@Function@16=??$RemoveThingFromTaskList@VCVillageTaskSecuritySweep@@@CTCVillage@@ABEXABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@@Z")
static char g_thing[4]; static int g_in, g_drop;
static unsigned long __fastcall Involved(Task* self, void*, void* thing) { CHECK(thing == g_thing); LogI("ask", self->Index); return g_in >> self->Index & 1 ? 0x5B5B5B01 : 0xFFFFFF00; }   // a bool: only al counts
static void __fastcall TakeOut(Task* self, void*, void* thing, bool* remove) { CHECK(thing == g_thing); LogI("out", self->Index); *remove = (g_drop >> self->Index & 1) != 0; }
static void Wrong() { ++g_fails; printf("wrong slot\n"); exit(1); }
static void* g_table[12];
static void Tables() { int i; for (i = 0; i < 12; ++i) g_table[i] = (void*)Wrong; g_table[5] = (void*)Involved; g_table[6] = (void*)TakeOut; for (i = 0; i < 4; ++i) g_task[i].Table = g_table; }
extern "C" void __fastcall Release(Counted* c) { CHECK(c->Block && c->Block->Data == c->Data); LogI("release", ((Task*)c->Data)->Index); --c->Block->Count; c->Data = 0; c->Block = 0; }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskBase@@@@QAEXXZ=@Release@4")
extern "C" Node** __fastcall Erase(Node** list, void*, Node** result, Node* at) { CHECK(*list == &g_head); LogI("erase", IndexOf(at)); at->Prev->Next = at->Next; at->Next->Prev = at->Prev; *result = at->Next; at->Next = at->Prev = 0; return result; }
#pragma comment(linker, "/alternatename:?erase@?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@2@U32@@Z=@Erase@16")
int main()
{
    Tables(); Node* list = &g_head;
    for (int n = 0; n <= 4; ++n) for (g_in = 0; g_in < 1 << n; ++g_in) for (g_drop = 0; g_drop < 1 << n; ++g_drop) {
        Build(n); char expect[300] = ""; Node* p = &g_head; int k;
        for (k = 0; k < n; ++k) { sprintf(expect + strlen(expect), "ask%d release%d ", k, k); if (g_in >> k & 1) sprintf(expect + strlen(expect), g_drop >> k & 1 ? "out%d erase%d " : "out%d ", k, k); }
        Poison(); Function((void*)0x99, 0, g_thing, &list); EXPECT(expect); Counts();
        for (k = 0; k < n; ++k) if (!(g_in & g_drop & 1 << k)) { CHECK(p->Next == &g_node[k]); p = &g_node[k]; } CHECK(p->Next == &g_head);
    }
    printf(g_fails ? "006609f6_TEST FAIL\n" : "006609f6_TEST PASS\n");
    return g_fails ? 1 : 0;
}
