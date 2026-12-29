// Behaviour test for 0x0059FAFE: CTCInventoryTrade::RefreshEntriesAmountsAndAvailabilitiesPC
// linked with the row's own object; the function it calls for each entry is the test's own.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct SCount { long Count; void (__fastcall* Delete)(void*); void* Data; };                              // the block behind a CCountedPointer
struct SComponent;
struct SPointer { SComponent* Data; SCount* Info; };                                                      // CCountedPointer<NUISystem::CComponent>
struct SVector { SPointer* Start; SPointer* Finish; SPointer* EndOfStorage; };
struct SDeletion { long Method; void* List; };
struct SComponent { void** VTable; const char* Name; long Type; SDeletion Deletion; SVector Children; SPointer Items[6]; SComponent* Found; const char* Text; };
static void Note(const char* who, const char* what) { char line[128]; sprintf(line, "%s.%s", who, what); Log(line); }
extern "C" void __fastcall Unexpected() { printf("unexpected virtual call\n"); exit(1); }
static void* g_table[160];
static SComponent g_pool[24]; static int g_used;
static SComponent* New(const char* name, long type, long method)
{
    SComponent* c = g_pool + g_used++; memset(c, 0, sizeof(*c)); c->VTable = g_table; c->Name = name; c->Type = type; c->Deletion.Method = method; c->Children.Start = c->Children.Finish = c->Items; c->Children.EndOfStorage = c->Items + 6; return c;
}
static void Add(SComponent* parent, SComponent* child) { parent->Children.Finish->Data = child; ++parent->Children.Finish; }
struct SNode { long Color; SNode* Parent; SNode* Left; SNode* Right; SComponent* Key; SComponent* List; };         // the map's node, the key at +0x10
struct SMap { SNode* Header; unsigned long Count; };
static SMap g_map; static SNode g_header, g_node;
static void Map(SComponent* key) { memset(&g_header, 0, sizeof(g_header)); memset(&g_node, 0, sizeof(g_node)); g_map.Header = &g_header; g_header.Left = g_header.Right = key ? &g_node : &g_header; g_header.Parent = key ? &g_node : 0; g_node.Parent = &g_header; g_node.Key = key; g_map.Count = key != 0; }

struct SPair { unsigned long First; unsigned long Second; };
extern "C" const SVector* __fastcall GetChildren(SComponent* self) { return &self->Children; }
extern "C" long __fastcall GetType(SComponent* self) { return self->Type; }
extern "C" const SDeletion* __fastcall GetDeletion(SComponent* self) { return &self->Deletion; }
static char g_self;
extern "C" SPair* __fastcall Function(void* self, int, SPair* result, SComponent* component, SMap* lists);
#pragma comment(linker, "/alternatename:@Function@20=?RefreshEntriesAmountsAndAvailabilitiesPC@CTCInventoryTrade@@AAE?AU?$pair@KK@std@@PAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@3@@Z")

extern "C" SPair* __fastcall Recurse(void* self, int, SPair* result, SComponent* component, SMap* lists) { CHECK(self == &g_self && lists == &g_map); Note(component->Name, "count"); result->First = component->Name[0] == 'E' ? 10 : 100; result->Second = component->Name[0] == 'E' ? 3 : 40; return result; }
#pragma comment(linker, "/alternatename:?RecurseRefreshEntriesAmountsAndAvailabilitiesPC@CTCInventoryTrade@@AAE?AU?$pair@KK@std@@PAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@3@@Z=@Recurse@20")
static SComponent* C;
static void Run(unsigned long first, unsigned long second, const char* log)
{
    SPair result[2] = { { 77, 78 }, { 79, 80 } };
    CHECK(Function(&g_self, 0, result, C, &g_map) == result);
    CHECK(result[0].First == first && result[0].Second == second && result[1].First == 79 && result[1].Second == 80); EXPECT(log);
}
static void Start(long type) { g_used = 0; C = New("C", type, 0); Map(0); }
int main()
{
    for (int i = 0; i < 160; ++i) g_table[i] = (void*)Unexpected;
    g_table[53] = (void*)GetChildren; g_table[63] = (void*)GetDeletion; g_table[65] = (void*)GetType;
    SComponent* m;
    Start(8); Run(0, 0, "");                                                   // an empty list
    Start(9); Add(C, New("E", 7, 0)); Map(C); g_node.List = C; Run(0, 0, "");  // not a list: nothing is counted
    Start(8); Add(C, New("E", 7, 0)); Add(C, New("X", 6, 0)); Add(C, New("F", 7, 2)); Run(112, 43, "E.count F.count ");           // no mapped list: one and its own numbers for each entry
    m = New("M", 8, 0); Map(C); g_node.List = m; Run(0, 0, "");                // a mapped list, empty
    Add(m, New("a", 7, 0)); Add(m, New("b", 7, 2)); Add(m, New("c", 6, 0)); Add(m, New("d", 7, 0)); Run(2, 2, "");                 // its entries with a 0 in slot 63 count in both numbers
    Map(m); g_node.List = m; Run(112, 43, "E.count F.count ");                 // a list mapped to another component
    printf(g_fails ? "0059fafe_TEST FAIL\n" : "0059fafe_TEST PASS\n");
    return g_fails ? 1 : 0;
}
