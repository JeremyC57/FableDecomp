// Behaviour test for 0x0065FF8E: CTCVillage::IsTaskTaken<CVillageTaskTorch>
// No task for the thing: false. Else the answer of the found task, asked through its slot 9.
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

extern "C" int __fastcall Function(void* self, void*, void* thing, Node** tasks);
#pragma comment(linker, "/alternatename:@Function@16=??$IsTaskTaken@VCVillageTaskTorch@@@CTCVillage@@ABE_NABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@@Z")
static int g_at, g_calls; static char g_thing[4];
class CVillageTaskTorch; class CIsThingInvolvedWithTask { public: void* Thing; }; template<class T> class CCountedPointer;
namespace std { template<class T> struct _Nonconst_traits; template<class T, class R> struct _List_iterator { void* At; _List_iterator(void* p) : At(p) { } _List_iterator(const _List_iterator& o) : At(o.At) { } };
struct input_iterator_tag; template<class I, class P> I __fastcall __find_if(I first, I last, P pred, const input_iterator_tag& tag); template<class I, class P> I __fastcall find_if(I first, I last, P pred); }
typedef std::_List_iterator<CCountedPointer<CVillageTaskTorch>, std::_Nonconst_traits<CCountedPointer<CVillageTaskTorch> > > Iter;
namespace std { template<> Iter __fastcall find_if(Iter first, Iter last, CIsThingInvolvedWithTask pred) { ++g_calls; CHECK(first.At == g_head.Next && last.At == &g_head && pred.Thing == g_thing); return Iter(g_at < 0 ? &g_head : &g_node[g_at]); } }
static bool g_taken; static bool __fastcall Taken(Task* self) { LogI("ask", self->Index); return g_taken; }
static void Wrong() { ++g_fails; printf("wrong slot\n"); exit(1); }
static void* g_table[12];
int main()
{
    int i; for (i = 0; i < 12; ++i) g_table[i] = (void*)Wrong; g_table[9] = (void*)Taken; for (i = 0; i < 4; ++i) g_task[i].Table = g_table;
    Node* list = &g_head; Build(3);
    for (int k = 0; k < 2; ++k) for (g_at = -1; g_at < 3; ++g_at) {
        g_taken = k != 0; g_calls = 0; char expect[40] = ""; if (g_at >= 0) sprintf(expect, "ask%d ", g_at);
        Poison(); CHECK((Function((void*)0x99, 0, g_thing, &list) & 0xFF) == (g_at >= 0 && k)); EXPECT(expect); CHECK(g_calls == 1); Counts();
    }
    printf(g_fails ? "0065ff8e_TEST FAIL\n" : "0065ff8e_TEST PASS\n");
    return g_fails ? 1 : 0;
}
