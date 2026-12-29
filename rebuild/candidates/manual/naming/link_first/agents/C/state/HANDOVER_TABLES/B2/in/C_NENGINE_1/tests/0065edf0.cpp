// Behaviour test for 0x0065EDF0: CVillageTaskHorn's scalar deleting destructor
// The destructor runs in full; the task goes to operator delete only with bit 0 of the flags; the task is the answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCVillageTaskHorn@@@@QAE@PAVCVillageTaskHorn@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CIsHornTaskWithThisHorn@@QAE@V?$CIntelligentPointer@VCThing@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??RCIsHornTaskWithThisHorn@@QBE_NV?$CCountedPointer@VCVillageTaskHorn@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCVillageTaskBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?AssignCreatureToTask@CVillageTaskHorn@@UAEXABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTaskType@CVillageTaskHorn@@UBE?AW4EVillageTaskType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCreatureAssignedToTask@CVillageTaskHorn@@UBE_NABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsTaskAvailable@CVillageTaskHorn@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsThingInvolvedWithTask@CVillageTaskHorn@@UBE_NABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsTimeBetween@CGameTimeManager@@QBE_NJJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsValid@CVillageTaskHorn@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskHorn@@@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RemoveThingFromAllTasks@CTCVillage@@AAEXABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RemoveThingFromTask@CVillageTaskHorn@@UAEXABVCThing@@AA_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?insert@?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskHorn@@@@@Z=_Unused")
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Smart { void* Table; void* Item; }; struct Task { void* Table; long Base; Smart Horn; Smart Creature; }; static Task g_task;
extern "C" { extern void* g_table[]; extern void* g_baseTable[]; extern void* g_creatureTable[]; }
#pragma comment(linker, "/alternatename:_g_table=??_7CVillageTaskHorn@@6B@")
#pragma comment(linker, "/alternatename:_g_baseTable=??_7CVillageTaskBase@@6B@")
#pragma comment(linker, "/alternatename:_g_creatureTable=??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@")

extern "C" Task* __fastcall Function(Task* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCVillageTaskHorn@@UAEPAXI@Z")
extern "C" void __fastcall FreeSmart(Smart* p) { CHECK(g_task.Table == (void*)0x77); Log(p == &g_task.Horn ? "horn" : p == &g_task.Creature ? "creature" : "?"); }
extern "C" void __fastcall Object(Task* self) { CHECK(self == &g_task && self->Table == g_baseTable); Log("object"); }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreeSmart@4")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@Object@4")
void __cdecl operator delete(void* p) { CHECK(p == &g_task); Log("delete"); }
int main()
{
    for (unsigned int flags = 0; flags < 5; ++flags) { g_task.Table = (void*)0x77; Poison(); CHECK(Function(&g_task, 0, flags) == &g_task); EXPECT(flags & 1 ? "creature horn object delete " : "creature horn object "); }
    printf(g_fails ? "0065edf0_TEST FAIL\n" : "AUTO_TINY_0065edf0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
