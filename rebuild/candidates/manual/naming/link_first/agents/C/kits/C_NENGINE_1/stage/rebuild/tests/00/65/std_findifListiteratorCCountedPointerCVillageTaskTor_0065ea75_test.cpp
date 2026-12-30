// Behaviour test for 0x0065EA75: std::__find_if over the torch tasks with CIsThingInvolvedWithTask
// Lists of none to four tasks: each is asked through its slot 5 with the stored thing until one says yes; every looked-at task was converted and released once.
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

extern "C" Node** __fastcall Function(Node** result, void* tag, Node* first, Node* last, void* pred);
#pragma comment(linker, "/alternatename:@Function@20=??$__find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@VCIsThingInvolvedWithTask@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@0@U10@0VCIsThingInvolvedWithTask@@ABUinput_iterator_tag@0@@Z")
static int g_yes; static char g_thing[4];
static unsigned long __fastcall Involved(Task* self, void*, void* thing) { CHECK(thing == g_thing); LogI("ask", self->Index); return self->Index == g_yes ? 0x5B5B5B01 : 0xFFFFFF00; }   // a bool: only al counts
static void Wrong() { ++g_fails; printf("wrong slot\n"); exit(1); }
static void* g_table[12];
extern "C" void __fastcall Release(Counted* c) { CHECK(c->Block && c->Block->Data == c->Data); LogI("release", ((Task*)c->Data)->Index); --c->Block->Count; c->Data = 0; c->Block = 0; }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskBase@@@@QAEXXZ=@Release@4")
int main()
{
    int i; for (i = 0; i < 12; ++i) g_table[i] = (void*)Wrong; g_table[5] = (void*)Involved; for (i = 0; i < 4; ++i) g_task[i].Table = g_table;
    for (int n = 0; n <= 4; ++n) for (g_yes = 0; g_yes <= 4; ++g_yes) {
        Build(n); Node* found = 0; char expect[200] = "";
        for (int k = 0; k < n && k <= g_yes; ++k) sprintf(expect + strlen(expect), "ask%d release%d ", k, k);
        Poison(); CHECK(Function(&found, 0, g_head.Next, &g_head, g_thing) == &found); EXPECT(expect); CHECK(found == (g_yes < n ? &g_node[g_yes] : &g_head)); Counts();
    }
    printf(g_fails ? "0065ea75_TEST FAIL\n" : "0065ea75_TEST PASS\n");
    return g_fails ? 1 : 0;
}
