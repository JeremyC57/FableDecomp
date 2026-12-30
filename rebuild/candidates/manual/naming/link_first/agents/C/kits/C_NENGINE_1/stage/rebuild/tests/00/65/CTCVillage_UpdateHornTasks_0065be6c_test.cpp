// Behaviour test for 0x0065BE6C: CTCVillage::UpdateHornTasks
// Up to three horns, some with a task already, at every combination of curfew and "tasks added": inside the curfew each horn without a task gets one, once; outside the horns leave all tasks, once. Every pointer and count that is made is released.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCVillageTaskBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCVillageTaskHorn@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?AssignCreatureToTask@CVillageTaskHorn@@UAEXABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTaskType@CVillageTaskHorn@@UBE?AW4EVillageTaskType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsCreatureAssignedToTask@CVillageTaskHorn@@UBE_NABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsTaskAvailable@CVillageTaskHorn@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsThingInvolvedWithTask@CVillageTaskHorn@@UBE_NABVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsValid@CVillageTaskHorn@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?RemoveThingFromTask@CVillageTaskHorn@@UAEXABVCThing@@AA_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Smart { void* Table; void* Item; }; struct Task { void* Table; long Base; Smart Horn; Smart Creature; }; struct Counted { Task* Data; long* Count; };
struct HornNode { HornNode* Next; HornNode* Prev; Smart Horn; }; struct TaskNode { TaskNode* Next; TaskNode* Prev; Counted Item; };
extern "C" void __fastcall Function(char* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateHornTasks@CTCVillage@@AAEXXZ")
static char g_village[0xC0], g_def[0xF0], g_world[0x20], g_clock[4], g_thing[3]; static void* g_defTable[2]; static bool g_curfew; static int g_smart, g_new, g_counts; static Task g_tasks[6]; static long g_count[6]; static HornNode g_horns[4]; static TaskNode g_nodes[7];
extern "C" void* __fastcall World(void* self) { CHECK(self == g_village); return g_world; }
extern "C" int __fastcall Between(void* clock, void*, long from, long to) { CHECK(clock == g_clock && from == 2200 && to == 700 && At<long>(g_def, 4) == 7); return 0x5500 | (int)g_curfew; }
extern "C" Smart* __fastcall MakeSmart(Smart* self, void*, void* item) { ++g_smart; self->Table = 0; self->Item = item; return self; }
extern "C" Smart* __fastcall CopySmart(Smart* self, void*, const Smart* x) { ++g_smart; self->Table = 0; self->Item = x->Item; return self; }
extern "C" Smart* __fastcall EmptySmart(Smart* self) { ++g_smart; self->Item = 0; return self; }
extern "C" void __fastcall FreeSmart(Smart* self) { --g_smart; CHECK(self->Item >= g_thing && self->Item < g_thing + 3); self->Item = 0; }
extern "C" void* __fastcall Item(const Smart* self) { return self->Item; }
extern "C" Smart* __fastcall MakeFinder(Smart* self, void*, Smart horn) { CopySmart(self, 0, &horn); FreeSmart(&horn); return self; }
extern "C" int __fastcall Find(const Smart* self, void*, Counted task) { CHECK(*task.Count > 1); --*task.Count; return 0x5500 | (int)(task.Data->Horn.Item == self->Item); }
extern "C" void* __fastcall Object(Task* self) { self->Base = 0; return self; }
extern "C" Counted* __fastcall MakeCounted(Counted* self, void*, Task* task) { CHECK(task == &g_tasks[3 + g_counts]); self->Data = task; self->Count = &g_count[3 + g_counts++]; *self->Count = 1; return self; }
extern "C" void __fastcall FreeCounted(Counted* self) { CHECK(*self->Count == 2); --*self->Count; }
extern "C" TaskNode** __fastcall Insert(TaskNode** list, void*, TaskNode** result, TaskNode* position, const Counted* x) { CHECK((char*)list == g_village + 0x50 && position == &g_nodes[6]); char b[20]; sprintf(b, "task%d", (int)((char*)x->Data->Horn.Item - g_thing)); Log(b); TaskNode* n = &g_nodes[x->Data - g_tasks]; n->Item = *x; ++*x->Count; n->Next = position; n->Prev = position->Prev; n->Prev->Next = n; position->Prev = n; *result = n; return result; }
extern "C" void __fastcall Leave(void* self, void*, char* thing) { CHECK(self == g_village); char b[20]; sprintf(b, "leave%d", (int)(thing - g_thing)); Log(b); }
void* __cdecl operator new(unsigned int size) { CHECK(size == sizeof(Task)); return &g_tasks[3 + g_new++]; }
static void __fastcall GoneDef(void*) { Log("def-gone"); }
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?IsTimeBetween@CGameTimeManager@@QBE_NJJ@Z=@Between@16")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@MakeSmart@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z=@CopySmart@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@EmptySmart@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreeSmart@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:??0CIsHornTaskWithThisHorn@@QAE@V?$CIntelligentPointer@VCThing@@@@@Z=@MakeFinder@16")
#pragma comment(linker, "/alternatename:??RCIsHornTaskWithThisHorn@@QBE_NV?$CCountedPointer@VCVillageTaskHorn@@@@@Z=@Find@16")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@Object@4")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCVillageTaskHorn@@@@QAE@PAVCVillageTaskHorn@@@Z=@MakeCounted@12")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskHorn@@@@QAEXXZ=@FreeCounted@4")
#pragma comment(linker, "/alternatename:?insert@?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskHorn@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskHorn@@@@@Z=@Insert@20")
#pragma comment(linker, "/alternatename:?RemoveThingFromAllTasks@CTCVillage@@AAEXABVCThing@@@Z=@Leave@12")
int main()
{
    for (int horns = 0; horns < 4; ++horns) for (int known = 0; known < 1 << horns; ++known) for (int k = 0; k < 4; ++k) {
        int i, tasks = 0; memset(g_village, 0x5B, sizeof g_village); g_curfew = k & 1; bool added = (k & 2) != 0; g_village[0x7B] = added; At<void*>(g_village, 0x94) = g_def; g_defTable[1] = (void*)GoneDef; At<void*>(g_def, 0) = g_defTable; At<long>(g_def, 4) = 5; At<long>(g_def, 0xDC) = 2200; At<long>(g_def, 0xE0) = 700; At<void*>(g_world, 0x1C) = g_clock;
        for (i = 0; i <= horns; ++i) { g_horns[i].Next = &g_horns[i == horns ? 0 : i + 1]; g_horns[i].Horn.Item = i ? g_thing + i - 1 : 0; } At<HornNode*>(g_village, 0x34) = &g_horns[0]; g_nodes[6].Next = g_nodes[6].Prev = &g_nodes[6]; g_nodes[6].Item.Data = 0; At<TaskNode*>(g_village, 0x50) = &g_nodes[6];
        for (i = 0; i < horns; ++i) if (known >> i & 1) { Task* t = &g_tasks[tasks]; t->Horn.Item = g_thing + i; g_count[tasks] = 1; TaskNode* n = &g_nodes[tasks++]; n->Item.Data = t; n->Item.Count = &g_count[t - g_tasks]; n->Next = &g_nodes[6]; n->Prev = g_nodes[6].Prev; n->Prev->Next = n; g_nodes[6].Prev = n; }
        char want[100] = ""; for (i = 0; i < horns; ++i) if (g_curfew ? !added && !(known >> i & 1) : added) sprintf(want + strlen(want), g_curfew ? "task%d " : "leave%d ", i); g_smart = g_new = g_counts = 0; Poison(); Function(g_village); EXPECT(want); CHECK(g_village[0x7B] == (char)g_curfew && g_village[0x7A] == 0x5B && g_village[0x7C] == 0x5B && At<long>(g_def, 4) == 5);
        CHECK(g_smart == 2 * g_new && g_new == g_counts); for (i = 0; i < tasks; ++i) CHECK(g_count[i] == 1); for (i = 0; i < g_new; ++i) CHECK(g_count[3 + i] == 1);
    }
    printf(g_fails ? "0065be6c_TEST FAIL\n" : "0065be6c_TEST PASS\n");
    return g_fails ? 1 : 0;
}
