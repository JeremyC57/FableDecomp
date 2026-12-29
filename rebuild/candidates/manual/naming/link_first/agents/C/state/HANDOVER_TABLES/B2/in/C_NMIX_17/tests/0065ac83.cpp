// Behaviour test for 0x0065AC83: CTCVillage::HomeUsersAreAsleep(home) -- whether a living villager calls the building home and all who do are asleep in bed
// Three villagers, each absent, dead, at home elsewhere, awake or asleep: all 125 cases, with the component in the map and behind its end; order of the calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
// a village with a list of people; the node of a list is {next, previous, intelligent pointer}
struct Node { Node* Next; Node* Prev; char Pointer[8]; };
static Node* NewList(int count) { Node* head = (Node*)malloc(sizeof(Node)); head->Next = head->Prev = head; for (int i = 0; i < count; ++i) { Node* n = (Node*)calloc(1, sizeof(Node)); n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n; } return head; }
static Node* Nth(Node* head, int k) { Node* n = head->Next; while (k--) n = n->Next; return n; }
static char g_self[0x100], g_things[8][0x200]; static void* g_components[8][6];
static void SetComponent(int k, int type, void* component) { char* t = g_things[k]; memset(t + 0x20, 0, 0x34); At<unsigned long>(t, 0x20 + (type >> 5) * 4) |= 1UL << (type & 31); g_components[k][0] = (void*)(type - 1); g_components[k][1] = g_self; g_components[k][2] = (void*)type; g_components[k][3] = component; g_components[k][4] = (void*)(type + 1); g_components[k][5] = g_self; At<void*>(t, 0x44) = g_components[k]; At<void*>(t, 0x48) = g_components[k] + 6; }
// the bit of the thing stays set, but its map lacks the entry, which lies behind the end now: the function takes the word behind the last entry
static void LoseComponent(int k) { void** e = g_components[k]; void *type = e[2], *component = e[3]; e[2] = e[4]; e[3] = e[5]; e[4] = type; e[5] = component; At<void*>(g_things[k], 0x48) = e + 4; }

extern "C" bool __fastcall Function(void* self, void* edx, void* home);
#pragma comment(linker, "/alternatename:@Function@12=?HomeUsersAreAsleep@CTCVillage@@AAE_NPAVCThingBuilding@@@Z")
static char g_homes[2], g_modes[3]; static long g_modeType[3]; static void* g_modeTable[13]; static struct { void* Table; int Index; } g_mode[3]; static int g_state[3], g_asked;
static Node* g_head;
extern "C" void* __fastcall GetItem(const char* pointer)
{
    int k = 0; for (Node* n = g_head->Next; n != g_head; n = n->Next, ++k) if (pointer == n->Pointer) return g_state[k] ? g_things[k] : 0;
    for (k = 0; k < 3; ++k) if (pointer == g_things[k] + 0x168) return g_homes + (g_state[k] == 2);
    CHECK(!"pointer"); return 0;
}
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
extern "C" void* __fastcall GetMode(const void* manager) { int k = (char*)manager - g_modes; CHECK(k >= 0 && k < 3); ++g_asked; return &g_mode[k]; }
#pragma comment(linker, "/alternatename:?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ=@GetMode@4")
static long __fastcall GetType(void* mode) { return ((long*)mode)[1]; }
static long __fastcall Wrong(void*) { CHECK(!"slot"); return 0; }
int main()
{
    int k; for (k = 0; k < 13; ++k) g_modeTable[k] = (void*)Wrong; g_modeTable[1] = (void*)GetType; g_head = NewList(3); At<Node*>(g_self, 0x2C) = g_head;
    for (int c = 0; c < 250; ++c) {                                                      // 0 no thing, 1 dead (asleep, at home), 2 lives elsewhere, 3 at home awake, 4 at home asleep
        g_state[0] = c % 5; g_state[1] = c / 5 % 5; g_state[2] = c / 25 % 5; bool want = false; int asked = 0; for (k = 0; k < 3; ++k) { memset(g_things[k], 0, 0x200); g_things[k][0x91] = g_state[k] == 1 ? 1 : (char)0xFE; SetComponent(k, 49, g_modes + k); if (c >= 125) LoseComponent(k); g_mode[k].Table = g_modeTable; g_mode[k].Index = g_state[k] == 3 ? 12 + 2 * (c & 1) : 13; }
        for (k = 0; k < 3; ++k) { if (g_state[k] < 3) continue; ++asked; if (g_state[k] == 3) { want = false; break; } want = true; }
        g_asked = 0; CHECK((FillStack(), Function)(g_self, 0, g_homes) == want); CHECK(g_asked == asked);
    }
    At<Node*>(g_self, 0x2C) = NewList(0); CHECK(!(FillStack(), Function)(g_self, 0, g_homes));
    printf(g_fails ? "0065ac83_TEST FAIL\n" : "0065ac83_TEST PASS\n");
    return g_fails ? 1 : 0;
}
