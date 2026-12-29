// Behaviour test for 0x0065FA88: std::find_if over std::list<CCountedPointer<CVillageTaskSecuritySweep> > with CIsTask: the first node whose pointer is the given task, else the end
// linked with the row's own object. The reference counts are as before afterwards.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SCount { long Count; char Rest[12]; };                                  // what CCountedPointer keeps beside the object
struct SNode { SNode* Next; SNode* Previous; void* Task; SCount* Count; };
extern "C" SNode** __fastcall Function(SNode** result, int, SNode* first, SNode* last, void* task);
#pragma comment(linker, "/alternatename:@Function@20=??$find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@VCIsTask@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@0@U10@0VCIsTask@@@Z")
static SCount g_count[4]; static SNode g_n[5]; static char g_task[4];
static void Find(int first, int last, void* task, SNode* expected)
{
    SNode* result[2] = { 0, (SNode*)0x1234 }; int i;
    for (i = 0; i < 4; ++i) g_count[i].Count = 3 + i;
    CHECK(Function(result, 0, g_n + first, g_n + last, task) == result && result[0] == expected && result[1] == (SNode*)0x1234);
    for (i = 0; i < 4; ++i) CHECK(g_count[i].Count == 3 + i && g_n[i].Task == g_task + i && g_n[i].Next == g_n + i + 1);
}
int main()
{
    for (int i = 0; i < 4; ++i) { g_n[i].Next = g_n + i + 1; g_n[i + 1].Previous = g_n + i; g_n[i].Task = g_task + i; g_n[i].Count = g_count + i; }   // g_n[4] is the list's end node
    Find(0, 4, g_task, g_n); Find(0, 4, g_task + 2, g_n + 2); Find(0, 4, g_task + 3, g_n + 3);
    Find(0, 4, g_n, g_n + 4); Find(0, 2, g_task + 2, g_n + 2); Find(1, 4, g_task, g_n + 4); Find(4, 4, g_task, g_n + 4);                             // not there, behind the range, before it, an empty range
    printf(g_fails ? "0065fa88_TEST FAIL\n" : "0065fa88_TEST PASS\n");
    return g_fails ? 1 : 0;
}
