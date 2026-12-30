// Behaviour test for 0x0065EC3E: std::__find_if over the security-sweep tasks with CIsTask
// Lists of none to four tasks, searched for each of them and for a stranger: the first match or the end comes back, every looked-at task was converted and released once, no node changes. A task before or behind the range is not found.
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
#pragma comment(linker, "/alternatename:@Function@20=??$__find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@VCIsTask@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@0@U10@0VCIsTask@@ABUinput_iterator_tag@0@@Z")
extern "C" void __fastcall Release(Counted* c) { CHECK(c->Block && c->Block->Data == c->Data); LogI("release", ((Task*)c->Data)->Index); --c->Block->Count; c->Data = 0; c->Block = 0; }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskBase@@@@QAEXXZ=@Release@4")
int main()
{
    for (int n = 0; n <= 4; ++n) for (int want = 0; want <= 4; ++want) {
        Build(n); Node* found = 0; void* task = want < 4 ? (void*)&g_task[want] : (void*)0x77; char expect[200] = "";
        for (int k = 0; k < n && k <= want; ++k) sprintf(expect + strlen(expect), "release%d ", k);
        Poison(); CHECK(Function(&found, 0, g_head.Next, &g_head, task) == &found); EXPECT(expect);
        CHECK(found == (want < n ? &g_node[want] : &g_head)); Counts(); for (int i = 0; i < n; ++i) CHECK(g_node[i].Task.Data == &g_task[i] && g_node[i].Task.Block == &g_info[i]);
    }
    static const struct { int First, Last, Want, At; const char* Ran; } ranges[] = { { 1, 3, 3, 3, "release1 release2 " }, { 1, 4, 0, 4, "release1 release2 release3 " }, { 1, 4, 2, 2, "release1 release2 " }, { 2, 2, 2, 2, "" }, { 4, 4, 0, 4, "" } };
    for (int r = 0; r < 5; ++r) {                                                                              // the task stands behind the range, before it, in it; two empty ranges
        Build(4); Node* out[2] = { 0, (Node*)0x1234 }; Node* ends[5] = { &g_node[0], &g_node[1], &g_node[2], &g_node[3], &g_head };
        Poison(); CHECK(Function(out, 0, ends[ranges[r].First], ends[ranges[r].Last], &g_task[ranges[r].Want]) == out); EXPECT(ranges[r].Ran);
        CHECK(out[0] == ends[ranges[r].At] && out[1] == (Node*)0x1234); Counts();
    }
    printf(g_fails ? "0065ec3e_TEST FAIL\n" : "0065ec3e_TEST PASS\n");
    return g_fails ? 1 : 0;
}
