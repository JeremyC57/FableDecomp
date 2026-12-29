// Behaviour test for 0x0059E6BD: CTCInventoryTrade::RecurseRefreshEntriesAmountsAndAvailabilitiesPC
// linked with the row's own object, which also calls itself: the two counts, and the arrow that comes or goes.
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
static const void* g_live[32];                                                                            // the string objects alive, by address
static void Born(const void* p) { int i; for (i = 0; i < 32; ++i) CHECK(g_live[i] != p); for (i = 0; i < 32; ++i) if (!g_live[i]) { g_live[i] = p; return; } CHECK(!"room"); }
static bool Alive(const void* p) { for (int i = 0; i < 32; ++i) if (g_live[i] == p) return true; return false; }
static void Dies(const void* p) { CHECK(Alive(p)); for (int i = 0; i < 32; ++i) if (g_live[i] == p) g_live[i] = 0; }
static int g_names;                                                                                       // CCharString objects alive
extern "C" const char** __fastcall NameCtor(const char** self, int, const char* text, long length) { ++g_names; Born(self); CHECK(length == -1); *self = text; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NameCtor@16")
static SCount g_count;
extern "C" void __fastcall Deleted(void*) { Log("deleted"); }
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
#pragma comment(linker, "/alternatename:@Function@20=?RecurseRefreshEntriesAmountsAndAvailabilitiesPC@CTCInventoryTrade@@AAE?AU?$pair@KK@std@@PAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@3@@Z")
extern "C" void __fastcall NameDtor(const char** self) { --g_names; Dies(self); *self = 0; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@NameDtor@4")
static char g_manager; static SComponent* g_created;
extern "C" void* __fastcall GetManager() { return &g_manager; }
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@GetManager@0")
extern "C" SComponent* __fastcall Create(void* self, int, const char** name, unsigned long flag) { CHECK(self == &g_manager && (unsigned char)flag == 0 && g_names == 1); Note(*name, "create"); return g_created; }
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
extern "C" SPointer* __fastcall MakePointer(SPointer* self, int, SComponent* component) { CHECK(component == g_created); self->Data = component; self->Info = &g_count; g_count.Count = 1; g_count.Delete = Deleted; g_count.Data = component; return self; }
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z=@MakePointer@12")

extern "C" SComponent* __fastcall FindChild(SComponent* self, int, const char* name) { --g_names; Dies(&name); CHECK(!strcmp(name, "PC_MENU_ENTRY_ARROW")); Note(self->Name, "find"); return self->Found; }
extern "C" void __fastcall Available(SComponent* self) { Note(self->Name, "avail"); }
extern "C" void __fastcall Unavailable(SComponent* self) { Note(self->Name, "unavail"); }
extern "C" void __fastcall AddChild(SComponent* self, int, const SPointer* child) { CHECK(child->Data == g_created && child->Info == &g_count); ++child->Info->Count; Note(self->Name, "add"); }
static int g_lists;
extern "C" SDeletion* __fastcall DeletionCtor(SDeletion* self) { long* node = (long*)malloc(12); node[0] = node[1] = (long)node; self->Method = 77; self->List = node; ++g_lists; return self; }
extern "C" SDeletion* __fastcall DeletionCopy(SDeletion* self, int, const SDeletion* from) { ++g_lists; *self = *from; return self; }
extern "C" void __fastcall SetDeletion(SComponent* self, int, SDeletion value) { --g_lists; CHECK(value.Method == 1); Note(self->Name, "delete"); }  // UI_DELETE_THIS_INSTANCE
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@XZ=@DeletionCtor@4")
#pragma comment(linker, "/alternatename:??0CDeletion@NUISystem@@QAE@ABV01@@Z=@DeletionCopy@12")
static SComponent *C, *A;
static void Run(unsigned long first, unsigned long second, const char* log)
{
    SPair result[2] = { { 77, 78 }, { 79, 80 } }; g_names = g_lists = 0; g_count.Count = 1; g_created = A;
    CHECK(Function(&g_self, 0, result, C, &g_map) == result);
    CHECK(result[0].First == first && result[0].Second == second && result[1].First == 79 && result[1].Second == 80);
    if (result[0].First != first || result[0].Second != second) printf("   counts %lu %lu, expected %lu %lu\n", result[0].First, result[0].Second, first, second);
    EXPECT(log); CHECK(g_names == 0 && g_lists <= 1);
    CHECK(g_count.Count == 1);                                               // of a new arrow only the parent's reference is left
}
static void Start() { g_used = 0; C = New("C", 9, 0); A = New("A", 5, 0); Map(0); }
int main()
{
    for (int i = 0; i < 160; ++i) g_table[i] = (void*)Unexpected;
    g_table[8] = (void*)FindChild; g_table[53] = (void*)GetChildren; g_table[60] = (void*)AddChild; g_table[62] = (void*)SetDeletion; g_table[63] = (void*)GetDeletion; g_table[65] = (void*)GetType; g_table[93] = (void*)Unavailable; g_table[95] = (void*)Available;
    SComponent *l, *m, *e, *f;
    // no children: no arrow; one that is there goes
    Start(); Run(0, 0, "C.unavail C.find "); C->Found = A; Run(0, 0, "C.unavail C.find A.delete ");
    // children, but no list
    Start(); Add(C, e = New("E", 7, 0)); Run(0, 0, "C.unavail C.find ");
    // a mapped list: only its entries (type 7) that are not to be deleted count, in both numbers
    Start(); Add(C, New("T", 6, 0)); Add(C, New("L", 8, 0)); m = New("M", 8, 0); Add(m, New("a", 7, 0)); Add(m, New("b", 7, 2)); Add(m, New("c", 6, 0)); Add(m, New("d", 7, 0)); Map(C); g_node.List = m;
    Run(2, 2, "C.find C.avail PC_MENU_ENTRY_ARROW.create C.add "); C->Found = A; Run(2, 2, "C.find ");                  // the arrow is made once
    Add(C, New("L2", 8, 0)); Run(4, 4, "C.find ");                             // each list child counts the mapped list again
    // a mapped list without entries, and an empty one
    Start(); Add(C, New("L", 8, 0)); m = New("M", 8, 0); Map(C); g_node.List = m; Run(0, 0, "C.unavail C.find "); Add(m, New("a", 7, 1)); C->Found = A; Run(0, 0, "C.unavail C.find A.delete ");
    // no mapped list: the entries below the list child, each with its own call
    Start(); Add(C, l = New("L", 8, 0)); Add(l, New("E", 7, 0)); Add(l, New("X", 6, 0)); Add(l, New("F", 7, 3)); Run(1, 0, "E.unavail E.find C.find C.avail PC_MENU_ENTRY_ARROW.create C.add ");
    // two levels: E has a list with the entries G and H
    Start(); Add(C, l = New("L", 8, 0)); Add(l, e = New("E", 7, 0)); Add(e, f = New("K", 8, 0)); Add(f, New("G", 7, 0)); Add(f, New("H", 7, 0)); Run(3, 0, "G.unavail G.find H.unavail H.find E.find E.avail PC_MENU_ENTRY_ARROW.create E.add C.find C.avail PC_MENU_ENTRY_ARROW.create C.add ");
    // the entry has a mapped list: its second number comes up too
    Start(); Add(C, l = New("L", 8, 0)); Add(l, e = New("E", 7, 0)); Add(e, New("K", 8, 0)); m = New("M", 8, 0); Add(m, New("a", 7, 0)); Add(m, New("b", 7, 0)); Map(e); g_node.List = m; Run(3, 2, "E.find E.avail PC_MENU_ENTRY_ARROW.create E.add C.find C.avail PC_MENU_ENTRY_ARROW.create C.add ");
    printf(g_fails ? "0059e6bd_TEST FAIL\n" : "0059e6bd_TEST PASS\n");
    return g_fails ? 1 : 0;
}
