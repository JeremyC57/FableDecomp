// Behaviour test for 0x00660B5D: CTCVillage::RemoveThingFromTask<CVillageTaskHorn>
// linked with the row's own object: the task is asked, told, and leaves the list when it says so.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct SCount { long Count; void* Delete; void* Data; };
struct SNode { SNode* Next; SNode* Previous; void* Task; SCount* Info; };                                                                        // std::list<CCountedPointer<CVillageTaskHorn> >
struct SPointer { void* VTable; void* Item; };                                                                                                   // CIntelligentPointer<CVillageTaskBase>
struct STask { void** VTable; };
static void* g_table[10]; static STask g_tasks[3]; static SCount g_counts[3]; static SNode g_end; static SNode* g_list = &g_end; static char g_village, g_thing; static int g_which; static unsigned long g_involved, g_remove;
extern "C" void* __fastcall GetItem(const SPointer* self) { return self->Item; }
extern "C" void __fastcall PointerDtor(SPointer* self) { CHECK(self->Item == g_tasks + g_which); Log("release"); }
extern "C" void __fastcall Unexpected() { printf("unexpected virtual call\n"); exit(1); }
extern "C" unsigned long __fastcall IsInvolved(STask* self, int, const void* thing) { CHECK(self == g_tasks + g_which && thing == &g_thing); Log("involved"); return g_involved; }
extern "C" void __fastcall RemoveThing(STask* self, int, const void* thing, unsigned char* remove) { CHECK(self == g_tasks + g_which && thing == &g_thing); Log("remove"); *remove = (unsigned char)g_remove; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
extern "C" void __fastcall Function(const void* self, int, SPointer task, const void* thing, SNode** list);
#pragma comment(linker, "/alternatename:@Function@24=??$RemoveThingFromTask@VCVillageTaskHorn@@@CTCVillage@@ABEXV?$CIntelligentPointer@VCVillageTaskBase@@@@ABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@@Z")
static void Build() { g_end.Next = g_end.Previous = &g_end; for (int i = 0; i < 3; ++i) { SNode* n = (SNode*)malloc(sizeof(SNode)); n->Task = g_tasks + i; n->Info = g_counts + i; g_counts[i].Count = 4; n->Next = &g_end; n->Previous = g_end.Previous; g_end.Previous->Next = n; g_end.Previous = n; } }
static void Run(int which, unsigned long involved, unsigned long remove, const char* log, bool gone)
{
    Build(); g_which = which; g_involved = involved; g_remove = remove; SPointer task = { 0, g_tasks + which };
    Function(&g_village, 0, task, &g_thing, &g_list); EXPECT(log); CHECK(g_list == &g_end);
    int i, left = 0; SNode *p, *q; for (i = 0, p = g_end.Next; i < 3; ++i) if (!gone || i != which) { CHECK(p != &g_end && p->Task == g_tasks + i && p->Info == g_counts + i && p->Next->Previous == p); p = p->Next; ++left; } CHECK(p == &g_end && left == (gone ? 2 : 3));
    for (i = 0; i < 3; ++i) CHECK(g_counts[i].Count == (gone && i == which ? 3 : 4));                                                               // the list's reference is given back
    for (p = g_end.Next; p != &g_end; p = q) { q = p->Next; free(p); }
}
int main()
{
    int i; for (i = 0; i < 10; ++i) g_table[i] = (void*)Unexpected; g_table[5] = (void*)IsInvolved; g_table[6] = (void*)RemoveThing; for (i = 0; i < 3; ++i) g_tasks[i].VTable = g_table;
    for (i = 0; i < 3; ++i) { Run(i, 1, 1, "involved remove release ", true); Run(i, 1, 0, "involved remove release ", false); Run(i, 0xFFFFFF00, 1, "involved release ", false); }
    printf(g_fails ? "00660b5d_TEST FAIL\n" : "00660b5d_TEST PASS\n");
    return g_fails ? 1 : 0;
}
