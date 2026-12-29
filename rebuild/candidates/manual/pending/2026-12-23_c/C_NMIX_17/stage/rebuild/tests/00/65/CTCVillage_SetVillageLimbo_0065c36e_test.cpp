// Behaviour test for 0x0065C36E: CTCVillage::SetVillageLimbo(limbo) -- keeps the state; going into limbo takes the living villagers and locks the buildings, then clears the crimes
// Three villagers (absent, dead, plain, scripted without and with the control component) and two buildings; leaving limbo only keeps the state.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

// a village with a list of people; the node of a list is {next, previous, intelligent pointer}
struct Node { Node* Next; Node* Prev; char Pointer[8]; };
static Node* NewList(int count) { Node* head = (Node*)malloc(sizeof(Node)); head->Next = head->Prev = head; for (int i = 0; i < count; ++i) { Node* n = (Node*)calloc(1, sizeof(Node)); n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n; } return head; }
static Node* Nth(Node* head, int k) { Node* n = head->Next; while (k--) n = n->Next; return n; }
static char g_self[0x100], g_things[8][0x200]; static void* g_components[8][6];
static void SetComponent(int k, int type, void* component) { char* t = g_things[k]; memset(t + 0x20, 0, 0x34); At<unsigned long>(t, 0x20 + (type >> 5) * 4) |= 1UL << (type & 31); g_components[k][0] = (void*)(type - 1); g_components[k][1] = g_self; g_components[k][2] = (void*)type; g_components[k][3] = component; g_components[k][4] = (void*)(type + 1); g_components[k][5] = g_self; At<void*>(t, 0x44) = g_components[k]; At<void*>(t, 0x48) = g_components[k] + 6; }

extern "C" void __fastcall Function(void* self, void* edx, bool limbo);
#pragma comment(linker, "/alternatename:@Function@12=?SetVillageLimbo@CTCVillage@@QAEX_N@Z")
static int g_state[3], g_house[2], g_copies, g_scripted; static Node *g_people, *g_copy, *g_houses;
extern "C" void* __fastcall GetItem(const char* pointer)
{
    int k = 0; Node* n; for (n = g_copy->Next; n != g_copy; n = n->Next, ++k) if (pointer == n->Pointer) return g_state[k] ? g_things[k] : 0;
    for (k = 0, n = g_houses->Next; n != g_houses; n = n->Next, ++k) if (pointer == n->Pointer) return g_house[k] ? g_things[3 + k] : 0; CHECK(!"pointer"); return 0;
}
extern "C" void* __fastcall CopyList(Node** self, void*, Node* const* other) { CHECK(*other == g_people && (void*)other == g_self + 0x2C); g_copy = *self = NewList(3); ++g_copies; Log("copy"); return self; }
extern "C" void __fastcall Clear(Node** list) { CHECK(*list == g_copy); while (g_copy->Next != g_copy) { Node* n = g_copy->Next; g_copy->Next = n->Next; free(n); } --g_copies; Log("clear"); }
extern "C" bool __fastcall HasScript(const void* thing) { return g_state[((char*)thing - g_things[0]) / 0x200] >= 3; }
extern "C" void __fastcall SetLimbo(void* thing, void*, unsigned long in) { CHECK(in == 1); LogF("limbo%d", ((char*)thing - g_things[0]) / 0x200); }
extern "C" void __fastcall Lock(void* thing, void*, unsigned long lock, unsigned long silent) { CHECK(lock == 1 && silent == 0); LogF("lock%d", ((char*)thing - g_things[3]) / 0x200); }
extern "C" void __fastcall Crimes(void* self) { CHECK(self == g_self); Log("crimes"); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:??0?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE@ABV01@@Z=@CopyList@12")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?HasScriptThing@CThing@@QBE_NXZ=@HasScript@4")
#pragma comment(linker, "/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=@SetLimbo@12")
#pragma comment(linker, "/alternatename:?LockAllDoors@CThingBuilding@@QAEX_N0@Z=@Lock@16")
#pragma comment(linker, "/alternatename:?ClearCrimes@CTCVillage@@QAEXXZ=@Crimes@4")
int main()
{
    g_people = NewList(3); g_houses = NewList(2); At<Node*>(g_self, 0x28) = g_houses; At<Node*>(g_self, 0x2C) = g_people; At<char>(g_self, 0xB1) = At<char>(g_self, 0xB4) = 0x5A; int k;
    for (int c = 0; c < 2 * 125 * 9; ++c) {                                              // villager: 0 no thing, 1 dead, 2 no script, 3 script, 4 script and control component; building: 0 no thing, 1 dead, 2 alive
        g_state[0] = c % 5; g_state[1] = c / 5 % 5; g_state[2] = c / 25 % 5; g_house[0] = c / 125 % 3; g_house[1] = c / 375 % 3; bool limbo = c >= 1125; At<char>(g_self, 0xB2) = !limbo; At<char>(g_self, 0xB3) = 0; char want[200], *w = want; *w = 0;
        for (k = 0; k < 5; ++k) { int s = k < 3 ? g_state[k] : g_house[k - 3]; memset(g_things[k], 0, 0x200); g_things[k][0x91] = s == 1; SetComponent(k, s == 4 ? 31 : 30, g_self); g_things[k][0xD4] = k == 3 ? (char)0xFE : 0; }
        if (limbo) { w += sprintf(w, "copy "); for (k = 0; k < 3; ++k) if (g_state[k] == 2 || g_state[k] == 3) w += sprintf(w, "limbo%d ", k); for (k = 0; k < 2; ++k) if (g_house[k] == 2) w += sprintf(w, "lock%d ", k); sprintf(w, "crimes clear "); }
        (FillStack(), Function)(g_self, 0, limbo); EXPECT(want); CHECK(g_copies == 0 && At<char>(g_self, 0xB2) == limbo && At<char>(g_self, 0xB3) == limbo && At<char>(g_self, 0xB1) == 0x5A && At<char>(g_self, 0xB4) == 0x5A);
        for (k = 0; k < 3; ++k) CHECK(g_things[k][0x92] == (limbo && (g_state[k] == 2 || g_state[k] == 3) ? 0x40 : 0)); for (k = 3; k < 5; ++k) CHECK((unsigned char)g_things[k][0xD4] == ((k == 3 ? 0xFE : 0) | (limbo && g_house[k - 3] == 2)));
    }
    printf(g_fails ? "0065c36e_TEST FAIL\n" : "0065c36e_TEST PASS\n");
    return g_fails ? 1 : 0;
}
