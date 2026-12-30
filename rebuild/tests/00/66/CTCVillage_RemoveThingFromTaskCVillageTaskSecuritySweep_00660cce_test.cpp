// Behaviour test for 0x00660CCE: CTCVillage::RemoveThingFromTask<CVillageTaskSecuritySweep>
// A task without the thing stays as it is; an involved one drops it; when it asks for it, its node in the list is found, released and freed. The by-value pointer ends in every case.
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

struct Smart { void** Table; void* Data; };
extern "C" void __fastcall Function(void* self, void*, Smart task, void* thing, Node** tasks);
#pragma comment(linker, "/alternatename:@Function@24=??$RemoveThingFromTask@VCVillageTaskSecuritySweep@@@CTCVillage@@ABEXV?$CIntelligentPointer@VCVillageTaskBase@@@@ABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@@Z")
static char g_thing[4]; static int g_in, g_drop;
static unsigned long __fastcall Involved(Task* self, void*, void* thing) { CHECK(thing == g_thing); LogI("ask", self->Index); return g_in >> self->Index & 1 ? 0x5B5B5B01 : 0xFFFFFF00; }   // a bool: only al counts
static void __fastcall TakeOut(Task* self, void*, void* thing, bool* remove) { CHECK(thing == g_thing); LogI("out", self->Index); *remove = (g_drop >> self->Index & 1) != 0; }
static void Wrong() { ++g_fails; printf("wrong slot\n"); exit(1); }
static void* g_table[12];
static void Tables() { int i; for (i = 0; i < 12; ++i) g_table[i] = (void*)Wrong; g_table[5] = (void*)Involved; g_table[6] = (void*)TakeOut; for (i = 0; i < 4; ++i) g_task[i].Table = g_table; }
static int g_ended, g_held;
extern "C" void* __fastcall Item(Smart* p) { CHECK(p->Table == (void**)0x5150); return p->Data; }
extern "C" void __fastcall EndSmart(Smart* p) { CHECK(p->Data == g_task + g_held); ++g_ended; Log("end"); }
extern "C" void __cdecl free(void* p) { if (!g_on) return; LogI("free", IndexOf((Node*)p)); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndSmart@4")
int main()
{
    Tables(); Node* list = &g_head;
    for (int at = 0; at < 4; ++at) for (int k = 0; k < 4; ++k) {
        Build(4); g_held = at; g_in = k & 1 ? 1 << at : 0xF & ~(1 << at); g_drop = k & 2 ? 1 << at : 0xF & ~(1 << at); g_ended = 0; char expect[100]; sprintf(expect, k & 1 ? k & 2 ? "ask%d out%d free%d end " : "ask%d out%d end " : "ask%d end ", at, at, at);
        Smart task = { (void**)0x5150, &g_task[at] }; Poison(); Function((void*)0x99, 0, task, g_thing, &list); EXPECT(expect); CHECK(g_ended == 1); CHECK(g_info[at].Count == (k == 3 ? 6 : 7) && g_info[(at + 1) & 3].Count == 7);
        Node* p = &g_head; for (int i = 0; i < 4; ++i) if (k != 3 || i != at) { CHECK(p->Next == &g_node[i] && g_node[i].Prev == p && g_node[i].Task.Data == &g_task[i] && g_node[i].Task.Block == &g_info[i]); p = &g_node[i]; } CHECK(p->Next == &g_head && g_head.Prev == p && list == &g_head);
    }
    printf(g_fails ? "00660cce_TEST FAIL\n" : "00660cce_TEST PASS\n");
    return g_fails ? 1 : 0;
}
