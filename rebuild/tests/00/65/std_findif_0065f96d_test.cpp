// Behaviour test for 0x0065F96D, linked with the row's object: std::__find_if with CIsHornTaskWithThisHorn over the list of the horn tasks
// The first task the predicate accepts, or last. Each task goes to the predicate as a counted copy; the predicate, which came by value, is destroyed once, after the search.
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

struct Smart { void* Table; void* Thing; };                                                                     // CIsHornTaskWithThisHorn: one CIntelligentPointer<CThing>
extern "C" Node** __fastcall Function(Node** result, void* tag, Node* first, Node* last, Smart pred);
#pragma comment(linker, "/alternatename:@Function@24=??$__find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@VCIsHornTaskWithThisHorn@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@0@U10@0VCIsHornTaskWithThisHorn@@ABUinput_iterator_tag@0@@Z")
static int g_yes, g_asked; static char g_thing[4], g_mark; static Smart* g_copy; static Smart* g_dropped[4]; static int g_copies, g_drops;
extern "C" Smart* __fastcall CopyThing(Smart* self, void*, const Smart* other) { CHECK(other->Thing == g_thing && other->Table == &g_mark && g_asked == 0); ++g_copies; g_copy = self; self->Table = &g_mark; self->Thing = other->Thing; return self; }
extern "C" void __fastcall DropThing(Smart* self) { CHECK(self->Thing == g_thing && g_drops < 4); if (g_drops < 4) g_dropped[g_drops++] = self; self->Thing = 0; }
extern "C" bool __fastcall Ask(const Smart* self, void*, Task* task, Info* block)                                  // the task comes by value: the function gives the count back
{
    CHECK(self->Thing == g_thing && self->Table == &g_mark && g_drops == 0 && (g_copies == 0 || self == g_copy)); CHECK(block == &g_info[task->Index] && block->Count == 8 && task == &g_task[task->Index]);
    LogI("ask", task->Index); ++g_asked; --block->Count; return task->Index == g_yes;
}
extern "C" void __fastcall Release(Counted*) { ++g_fails; printf("ReleaseData is not called here\n"); }
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z=@CopyThing@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropThing@4")
#pragma comment(linker, "/alternatename:??RCIsHornTaskWithThisHorn@@QBE_NV?$CCountedPointer@VCVillageTaskHorn@@@@@Z=@Ask@16")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskHorn@@@@QAEXXZ=@Release@4")
int main()
{
    Smart pred = { &g_mark, g_thing };
    for (int n = 0; n <= 4; ++n) for (g_yes = 0; g_yes <= 4; ++g_yes) {
        Build(n); Node* found = 0; char expect[200] = ""; g_asked = g_copies = g_drops = 0; g_copy = 0;
        for (int k = 0; k < n && k <= g_yes; ++k) sprintf(expect + strlen(expect), "ask%d ", k);
        Poison(); CHECK(Function(&found, 0, g_head.Next, &g_head, pred) == &found); EXPECT(expect); CHECK(found == (g_yes < n ? &g_node[g_yes] : &g_head)); Counts();
        CHECK(g_copies == 0 && g_drops == 1);
    }
    printf(g_fails ? "0065f96d_TEST FAIL\n" : "0065f96d_TEST PASS\n");
    return g_fails ? 1 : 0;
}
