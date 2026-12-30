HT='''struct Smart { void* Table; void* Item; }; struct Task { void* Table; long Base; Smart Horn; Smart Creature; }; static Task g_task;
extern "C" { extern void* g_table[]; extern void* g_baseTable[]; extern void* g_creatureTable[]; }
#pragma comment(linker, "/alternatename:_g_table=??_7CVillageTaskHorn@@6B@")
#pragma comment(linker, "/alternatename:_g_baseTable=??_7CVillageTaskBase@@6B@")
#pragma comment(linker, "/alternatename:_g_creatureTable=??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@")
'''
T['0065edba']=(('CVillageTaskHorn::CVillageTaskHorn(CThing&)','Base object, the pointer to the horn, an empty pointer for the creature; then both class tables stand.'),0,POISON+HT+'''
extern "C" Task* __fastcall Function(Task* self, void*, void* thing);
extern "C" void* __fastcall Object(Task* self) { CHECK(self == &g_task); self->Table = 0; self->Base = 11; Log("object"); return self; }
extern "C" Smart* __fastcall MakeSmart(Smart* self, void*, void* item) { CHECK(self == &g_task.Horn && item == (void*)0x7001); self->Table = (void*)0x31; self->Item = item; Log("horn"); return self; }
extern "C" Smart* __fastcall EmptySmart(Smart* self) { CHECK(self == &g_task.Creature); self->Table = (void*)0x32; self->Item = 0; Log("creature"); return self; }
ALT ??0CBaseObject@@ = Object/0
ALT ??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z = MakeSmart/0
ALT ??0CBaseIntelligentPointer@@ = EmptySmart/0
int main()
{
    memset(&g_task, 0x5B, sizeof g_task); Poison(); CHECK(Function(&g_task, 0, (void*)0x7001) == &g_task); EXPECT("object horn creature ");
    CHECK(g_task.Table == g_table && g_task.Base == 11 && g_task.Horn.Table == (void*)0x31 && g_task.Horn.Item == (void*)0x7001 && g_task.Creature.Table == g_creatureTable && g_task.Creature.Item == 0);
}
''')
HD='''extern "C" void __fastcall FreeSmart(Smart* p) { CHECK(g_task.Table == (void*)0x77); Log(p == &g_task.Horn ? "horn" : p == &g_task.Creature ? "creature" : "?"); }
extern "C" void __fastcall Object(Task* self) { CHECK(self == &g_task && self->Table == g_baseTable); Log("object"); }
ALT ??1CBaseIntelligentPointer@@ = FreeSmart/0
ALT ??1CBaseObject@@ = Object/0
'''
T['0065ee0c']=(('CVillageTaskHorn::~CVillageTaskHorn()','The creature pointer, the horn pointer, then the base object under the table of CVillageTaskBase.'),0,POISON+HT+'''
extern "C" void __fastcall Function(Task* self);
'''+HD+'''int main()
{
    g_task.Table = (void*)0x77; Poison(); Function(&g_task); EXPECT("creature horn object ");
}
''')
T['0065edf0']=(('CVillageTaskHorn\'s scalar deleting destructor','The destructor runs in full; the task goes to operator delete only with bit 0 of the flags; the task is the answer.'),0,POISON+HT+'''
extern "C" Task* __fastcall Function(Task* self, void*, unsigned int flags);
'''+HD+'''void __cdecl operator delete(void* p) { CHECK(p == &g_task); Log("delete"); }
int main()
{
    for (unsigned int flags = 0; flags < 5; ++flags) { g_task.Table = (void*)0x77; Poison(); CHECK(Function(&g_task, 0, flags) == &g_task); EXPECT(flags & 1 ? "creature horn object delete " : "creature horn object "); }
}
''')
T['0065be6c']=(('CTCVillage::UpdateHornTasks','Up to three horns, some with a task already, at every combination of curfew and "tasks added": inside the curfew each horn without a task gets one, once; outside the horns leave all tasks, once. Every pointer and count that is made is released.'),0,POISON+'''struct Smart { void* Table; void* Item; }; struct Task { void* Table; long Base; Smart Horn; Smart Creature; }; struct Counted { Task* Data; long* Count; };
struct HornNode { HornNode* Next; HornNode* Prev; Smart Horn; }; struct TaskNode { TaskNode* Next; TaskNode* Prev; Counted Item; };
extern "C" void __fastcall Function(char* self);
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
ALT ?PeekWorld@CTCBase@@ = World/0
ALT ?IsTimeBetween@ = Between/0
ALT ??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z = MakeSmart/0
ALT ??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z = CopySmart/0
ALT ??0CBaseIntelligentPointer@@ = EmptySmart/0
ALT ??1CBaseIntelligentPointer@@ = FreeSmart/0
ALT ?GetPItem@ = Item/0
ALT ??0CIsHornTaskWithThisHorn@@ = MakeFinder/0
ALT ??RCIsHornTaskWithThisHorn@@ = Find/0
ALT ??0CBaseObject@@ = Object/0
ALT ??0?$CCountedPointer@VCVillageTaskHorn@@@@ = MakeCounted/0
ALT ?ReleaseData@ = FreeCounted/0
ALT ?insert@ = Insert/0
ALT ?RemoveThingFromAllTasks@ = Leave/0
int main()
{
    for (int horns = 0; horns < 4; ++horns) for (int known = 0; known < 1 << horns; ++known) for (int k = 0; k < 4; ++k) {
        int i, tasks = 0; memset(g_village, 0x5B, sizeof g_village); g_curfew = k & 1; bool added = (k & 2) != 0; g_village[0x7B] = added; At<void*>(g_village, 0x94) = g_def; g_defTable[1] = (void*)GoneDef; At<void*>(g_def, 0) = g_defTable; At<long>(g_def, 4) = 5; At<long>(g_def, 0xDC) = 2200; At<long>(g_def, 0xE0) = 700; At<void*>(g_world, 0x1C) = g_clock;
        for (i = 0; i <= horns; ++i) { g_horns[i].Next = &g_horns[i == horns ? 0 : i + 1]; g_horns[i].Horn.Item = i ? g_thing + i - 1 : 0; } At<HornNode*>(g_village, 0x34) = &g_horns[0]; g_nodes[6].Next = g_nodes[6].Prev = &g_nodes[6]; g_nodes[6].Item.Data = 0; At<TaskNode*>(g_village, 0x50) = &g_nodes[6];
        for (i = 0; i < horns; ++i) if (known >> i & 1) { Task* t = &g_tasks[tasks]; t->Horn.Item = g_thing + i; g_count[tasks] = 1; TaskNode* n = &g_nodes[tasks++]; n->Item.Data = t; n->Item.Count = &g_count[t - g_tasks]; n->Next = &g_nodes[6]; n->Prev = g_nodes[6].Prev; n->Prev->Next = n; g_nodes[6].Prev = n; }
        char want[100] = ""; for (i = 0; i < horns; ++i) if (g_curfew ? !added && !(known >> i & 1) : added) sprintf(want + strlen(want), g_curfew ? "task%d " : "leave%d ", i); g_smart = g_new = g_counts = 0; Poison(); Function(g_village); EXPECT(want); CHECK(g_village[0x7B] == (char)g_curfew && g_village[0x7A] == 0x5B && g_village[0x7C] == 0x5B && At<long>(g_def, 4) == 5);
        CHECK(g_smart == 2 * g_new && g_new == g_counts); for (i = 0; i < tasks; ++i) CHECK(g_count[i] == 1); for (i = 0; i < g_new; ++i) CHECK(g_count[3 + i] == 1);
    }
}
''')
for r,k in(('0065d507','Patrol'),('0065d533','PickCrops'),('0065d5a0','Horn'),('0065da6b','Base')): T[r]=(('CCountedPointer<CVillageTask%s>::ReleaseData()'%k,'One reference less; at zero the delete function gets the object and the count block is freed; the pointer is empty afterwards, also when it was empty before.'),0,POISON+'''struct Info { long Count; void (__fastcall* Delete)(void*); void* Data; }; struct Counted { void* Data; Info* Block; }; static Info g_info; static int g_object;
extern "C" void __fastcall Function(Counted* self);
static void __fastcall Destroy(void* p) { CHECK(p == &g_object && g_info.Count == 0); Log("object"); }
void __cdecl operator delete(void* p) { CHECK(p == &g_info); Log("block"); }
int main()
{
    for (long count = 1; count < 5; ++count) { g_info.Count = count; g_info.Delete = Destroy; g_info.Data = &g_object; Counted c = { &g_object, &g_info }; Poison(); Function(&c); EXPECT(count == 1 ? "object block " : ""); CHECK(g_info.Count == count - 1 && c.Data == 0 && c.Block == 0); }
    Counted e = { (void*)7, 0 }; Poison(); Function(&e); EXPECT(""); CHECK(e.Data == 0 && e.Block == 0);
}
''')
