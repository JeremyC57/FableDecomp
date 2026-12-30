// Behaviour test for 0x0065EDBA: CVillageTaskHorn::CVillageTaskHorn(CThing&)
// Base object, the pointer to the horn, an empty pointer for the creature; then both class tables stand.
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
#pragma comment(linker, "/alternatename:??0CIsHornTaskWithThisHorn@@QAE@V?$CIntelligentPointer@VCThing@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??RCIsHornTaskWithThisHorn@@QBE_NV?$CCountedPointer@VCVillageTaskHorn@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCVillageTaskBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCVillageTaskHorn@@UAEPAXI@Z=_Unused")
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

extern "C" Task* __fastcall Function(Task* self, void*, void* thing);
#pragma comment(linker, "/alternatename:@Function@12=??0CVillageTaskHorn@@QAE@AAVCThing@@@Z")
extern "C" void* __fastcall Object(Task* self) { CHECK(self == &g_task); self->Table = 0; self->Base = 11; Log("object"); return self; }
extern "C" Smart* __fastcall MakeSmart(Smart* self, void*, void* item) { CHECK(self == &g_task.Horn && item == (void*)0x7001); self->Table = (void*)0x31; self->Item = item; Log("horn"); return self; }
extern "C" Smart* __fastcall EmptySmart(Smart* self) { CHECK(self == &g_task.Creature); self->Table = (void*)0x32; self->Item = 0; Log("creature"); return self; }
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@Object@4")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@MakeSmart@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@EmptySmart@4")
int main()
{
    memset(&g_task, 0x5B, sizeof g_task); Poison(); CHECK(Function(&g_task, 0, (void*)0x7001) == &g_task); EXPECT("object horn creature ");
    CHECK(g_task.Table == g_table && g_task.Base == 11 && g_task.Horn.Table == (void*)0x31 && g_task.Horn.Item == (void*)0x7001 && g_task.Creature.Table == g_creatureTable && g_task.Creature.Item == 0);
    printf(g_fails ? "0065edba_TEST FAIL\n" : "0065edba_TEST PASS\n");
    return g_fails ? 1 : 0;
}
