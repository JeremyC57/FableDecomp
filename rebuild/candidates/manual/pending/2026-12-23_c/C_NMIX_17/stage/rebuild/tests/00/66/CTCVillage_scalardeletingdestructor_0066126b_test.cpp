// Behaviour test for 0x0066126B: CTCVillage::`scalar deleting destructor'(unsigned int) -- the destructor, then the block goes back when bit 0 of the flags is set
// The whole destructor runs (villagers, lists, definition as in the test of 0x0065B598), five values of the flags; the block goes back last and only for bit 0; the address of the village comes back.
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
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCVillage@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCVillage@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCVillage@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCVillage@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCVillage@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCVillage@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCVillage@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCVillage@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCVillage@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

// a village with a list of people; the node of a list is {next, previous, intelligent pointer}
struct Node { Node* Next; Node* Prev; char Pointer[8]; };
static Node* NewList(int count) { Node* head = (Node*)malloc(sizeof(Node)); head->Next = head->Prev = head; for (int i = 0; i < count; ++i) { Node* n = (Node*)calloc(1, sizeof(Node)); n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n; } return head; }
static Node* Nth(Node* head, int k) { Node* n = head->Next; while (k--) n = n->Next; return n; }
static char g_self[0x100], g_things[8][0x200]; static void* g_components[8][6];
static void SetComponent(int k, int type, void* component) { char* t = g_things[k]; memset(t + 0x20, 0, 0x34); At<unsigned long>(t, 0x20 + (type >> 5) * 4) |= 1UL << (type & 31); g_components[k][0] = (void*)(type - 1); g_components[k][1] = g_self; g_components[k][2] = (void*)type; g_components[k][3] = component; g_components[k][4] = (void*)(type + 1); g_components[k][5] = g_self; At<void*>(t, 0x44) = g_components[k]; At<void*>(t, 0x48) = g_components[k] + 6; }
// the bit of the thing stays set, but its map lacks the entry, which lies behind the end now: the function takes the word behind the last entry
static void LoseComponent(int k) { void** e = g_components[k]; void *type = e[2], *component = e[3]; e[2] = e[4]; e[3] = e[5]; e[4] = type; e[5] = component; At<void*>(g_things[k], 0x48) = e + 4; }

extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCTCVillage@@UAEPAXI@Z")
void __cdecl operator delete(void* memory) { CHECK(memory == g_self); Log("free"); }
static int g_state[3]; static Node* g_head; static char g_members[3]; static long g_def[2]; static void* g_defTable[2];
extern "C" void* __fastcall GetItem(const char* pointer) { int k = 0; for (Node* n = g_head->Next; n != g_head; n = n->Next, ++k) if (pointer == n->Pointer) return g_state[k] ? g_things[k] : 0; CHECK(!"pointer"); return 0; }
extern "C" void __fastcall SetVillage(void* member, void*, void* village) { CHECK(village == 0); LogF("leave%d", (char*)member - g_members); }
extern "C" void __fastcall Clear(void* list) { int at = (char*)list - g_self; LogF("%x", at); CHECK(at >= 0x28 && at <= 0x74); }
extern "C" void __fastcall EndTree(void* tree) { LogF("tree%x", (char*)tree - g_self); }
extern "C" void __fastcall EndPointer(void* pointer) { LogF("pointer%x", (char*)pointer - g_self); }
extern "C" void __fastcall EndBase(void* self) { CHECK(self == g_self); Log("base"); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetPVillage@CTCVillageMember@@QAEXPAVCTCVillage@@@Z=@SetVillage@12")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:??1?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAE@XZ=@EndTree@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndPointer@4")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@EndBase@4")
static void __fastcall Wrong(void*) { CHECK(!"slot"); }
static void __fastcall DefGone(void* def) { CHECK(def == g_def); Log("def"); }
int main()
{
    g_defTable[0] = (void*)Wrong; g_defTable[1] = (void*)DefGone;
    for (int c = 0; c < 162; ++c) { static const unsigned int flag[5] = { 0, 1, 2, 3, 0xFFFFFFFE }; unsigned int flags = flag[c % 5];
        g_state[0] = c % 3; g_state[1] = c / 3 % 3; g_state[2] = c / 9 % 3; int def = c / 27 % 3, k; memset(g_self, 0, sizeof g_self); for (k = 0x28; k <= 0x74; k += 4) if (k < 0x64 || k > 0x6C) At<Node*>(g_self, k) = NewList(k == 0x2C ? 3 : 0); g_head = At<Node*>(g_self, 0x2C);
        for (k = 0; k < 3; ++k) { memset(g_things[k], 0, 0x200); g_things[k][0x91] = g_state[k] == 1; SetComponent(k, 35, g_members + k); if (c >= 81) LoseComponent(k); }
        g_def[0] = (long)g_defTable; g_def[1] = def; At<void*>(g_self, 0x94) = def ? g_def : 0;
        CHECK((FillStack(), Function)(g_self, 0, flags) == g_self); char want[300]; want[0] = 0; for (k = 0; k < 3; ++k) if (g_state[k] == 2) sprintf(want + strlen(want), "leave%d ", k); strcat(want, "pointerdc pointerbd "); if (def == 1) strcat(want, "def ");
        strcat(want, "74 70 tree64 60 5c 58 54 50 4c 48 44 40 3c 38 34 30 2c 28 base "); if (flags & 1) strcat(want, "free "); EXPECT(want); CHECK(g_def[1] == (def ? def - 1 : 0) && At<void*>(g_self, 0x94) == 0);
    }
    printf(g_fails ? "0066126b_TEST FAIL\n" : "AUTO_TINY_0066126b_TEST PASS\n");
    return g_fails ? 1 : 0;
}
