// Behaviour test for 0x0065F116: CIsHornTaskWithThisHorn::operator()
// The horn of the functor against the horn of the task, which is asked at +8; the by-value task loses its reference in every case, and the last one takes the task along.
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

struct Smart { void* Table; void* Data; };
extern "C" int __fastcall Function(const Smart* self, void*, Counted task);
#pragma comment(linker, "/alternatename:@Function@16=??RCIsHornTaskWithThisHorn@@QBE_NV?$CCountedPointer@VCVillageTaskHorn@@@@@Z")
struct HornTask { void* Table; long Refs; Smart Horn; }; static void* g_deleted; static int g_blocks; void __cdecl operator delete(void* p) { CHECK(p == &g_info[0]); ++g_blocks; }
extern "C" void* __fastcall Item(const Smart* p) { return p->Data; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
static void __fastcall DeleteTask(void* p) { g_deleted = p; }
int main()
{
    for (int same = 0; same < 2; ++same) for (long count = 1; count < 4; ++count) {
        Smart horn = { (void*)0x31, (void*)0x7001 }; HornTask t = { (void*)0x32, 5, { (void*)0x33, (void*)(same ? 0x7001 : 0x7002) } }; g_info[0].Count = count; g_info[0].Data = &t; g_info[0].Delete = DeleteTask; g_deleted = 0; g_blocks = 0; Counted c = { &t, &g_info[0] };
        Poison(); CHECK((Function(&horn, 0, c) & 0xFF) == same); CHECK(g_info[0].Count == count - 1); CHECK(g_deleted == (count == 1 ? &t : 0) && g_blocks == (count == 1));
    }
    printf(g_fails ? "0065f116_TEST FAIL\n" : "0065f116_TEST PASS\n");
    return g_fails ? 1 : 0;
}
