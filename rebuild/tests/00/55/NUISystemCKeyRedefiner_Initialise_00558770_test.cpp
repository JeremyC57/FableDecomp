// Behaviour test for NUISystem::CKeyRedefiner::Initialise 0x00558770, linked with the row's object: the base is initialised; the action text and the key text are each created
// once, from the two components that the definition names, put into the child vector, initialised, given their parent and noted in the two members. The local text pointer starts
// empty (the stack is filled with the address of a count block that must stay as it is). Afterwards the child vector holds the only reference to each; the last owner's release destroys the component through slot 0 of its class table, with flag 1.
#include <stdio.h>
#include <string.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
struct SDef { void** table; long references; long fill[0x68]; };                                  // the UI definition: reference count at +4
struct SComponent { void** table; long fill[0x7f]; };
static int g_faults, g_news, g_frees, g_created, g_destroyed, g_defGone; static char g_pool[16][64]; static int g_live[16];
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
void* __cdecl operator new(size_t size) { if (g_news == 16 || size > 64) { Check(false, "operator new"); return g_pool[0]; } g_live[g_news] = 1; return g_pool[g_news++]; }
void __cdecl operator delete(void* block)
{
    int i = 0; while (i < g_news && g_pool[i] != block) ++i;
    Check(i < g_news && g_live[i] == 1, "a block that was not made here, or is freed twice"); if (i < g_news) g_live[i] = 0; ++g_frees;
}
static char g_manager[16]; static SDef g_def; static SComponent g_component[2];
extern "C" void* __fastcall Instance() { return g_manager; }
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check((self == &g_component[0] || self == &g_component[1]) && flag == 1, "slot 0"); ++g_destroyed; return self; }
static void __fastcall DefGone(void* self) { Check(self == &g_def && g_def.references == 0, "slot 1 of the definition"); ++g_defGone; }
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); ++g_faults; }
static void* g_table[160]; static void* g_otherTable[160]; static void* g_defTable[8];
static void MakeTables()
{
    for (int i = 0; i < 160; ++i) g_table[i] = g_otherTable[i] = (void*)OtherSlot;
    for (int k = 0; k < 8; ++k) g_defTable[k] = (void*)OtherSlot;
    g_table[0] = (void*)Destroy; g_defTable[1] = (void*)DefGone;
}
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
struct SVector { SPointer* start; SPointer* finish; SPointer* end; };
static SComponent g_redefiner; static SPointer g_children[4]; static int g_based, g_ready[2], g_parented[2];
extern "C" void __fastcall BaseInitialise(void* self) { Check(self == &g_redefiner && g_created == 0, "CClickable::Initialise"); ++g_based; }
static SDef** __fastcall LoadDef(void* self, int, SDef** result) { Check(self == &g_redefiner && g_based == 1, "LoadAndReturnDef"); ++g_def.references; *result = &g_def; return result; }
extern "C" void* __fastcall Create(void* self, int, long definition) { Check(self == g_manager && (definition == 11 || definition == 12), "CreateComponent"); ++g_created; return &g_component[definition - 11]; }
extern "C" void __fastcall PushBack(SVector* self, int, const SPointer* item)
{
    Check((char*)self == (char*)&g_redefiner + 0xb0 && item->info != 0 && item->info->references == 1 && item->info->data == item->data, "push_back"); if (g_faults) return;
    *self->finish++ = *item; ++item->info->references;
}
static int Which(void* self) { return self == &g_component[1]; }
static void __fastcall Initialise(void* self) { Check((self == &g_component[0] || self == &g_component[1]) && g_parented[Which(self)] == 0, "Initialise"); ++g_ready[Which(self)]; }
static void __fastcall SetParent(void* self, int, void* parent) { Check(parent == &g_redefiner && g_ready[Which(self)] == 1, "SetParent"); ++g_parented[Which(self)]; }
#pragma comment(linker, "/alternatename:?Initialise@CClickable@NUISystem@@UAEXXZ=@BaseInitialise@4")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@J@Z=@Create@12")
#pragma comment(linker, "/alternatename:?push_back@?$vector@V?$CCountedPointer@VCComponent@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=@PushBack@12")
extern "C" void __fastcall InitialiseRedefiner(void* self);
#pragma comment(linker, "/alternatename:@InitialiseRedefiner@4=?Initialise@CKeyRedefiner@NUISystem@@UAEXXZ")

static SInfo g_witness = { 1000, 0, 0 }; static void** g_dirty;
static void DirtyStack() { void* a[512]; for (int i = 0; i < 512; ++i) a[i] = &g_witness; g_dirty = a; }                  // a counted pointer of the row that does not start empty would let go of this one
static void Run(long action, long key, bool hasAction, bool hasKey, long references)
{
    static char old[2]; void** members = (void**)((char*)&g_redefiner + 0x194); SVector* children = (SVector*)((char*)&g_redefiner + 0xb0);
    members[0] = hasAction ? &old[0] : 0; members[1] = hasKey ? &old[1] : 0; children->start = children->finish = g_children; children->end = g_children + 4;
    g_def.references = references; ((long*)&g_def)[0x198 / 4] = action; ((long*)&g_def)[0x19c / 4] = key;
    g_news = g_frees = g_created = g_destroyed = g_defGone = g_based = 0; g_ready[0] = g_ready[1] = g_parented[0] = g_parented[1] = 0;
    DirtyStack(); InitialiseRedefiner(&g_redefiner); Check(g_witness.references == 1000, "the text pointer starts empty");
    if (g_faults) return;
    const bool made[2] = { action != 0 && !hasAction, key != 0 && !hasKey }; const int count = made[0] + made[1]; int at = 0;
    Check(g_based == 1 && g_created == count && g_news == count && g_frees == 0 && g_destroyed == 0 && children->finish - children->start == count, "number of components");
    for (int i = 0; i < 2; ++i) {
        Check(members[i] == (made[i] ? (void*)&g_component[i] : (i ? hasKey : hasAction) ? (void*)&old[i] : 0) && g_ready[i] == made[i] && g_parented[i] == made[i], "the member and the component");
        if (!made[i]) continue;
        SPointer& child = children->start[at++]; Check(child.data == &g_component[i] && child.info->references == 1, "the vector holds the only reference");
        child.info->destroy(child.info->data); Check(g_destroyed == at, "the last owner destroys the component through slot 0");
    }
    Check(g_def.references == references && g_defGone == (references == 0), "the definition is let go");
}
int main()
{
    MakeTables(); g_table[0xcc / 4] = (void*)SetParent; g_table[0xac / 4] = (void*)Initialise; g_otherTable[0x1b0 / 4] = (void*)LoadDef;
    g_component[0].table = g_component[1].table = g_table; g_redefiner.table = g_otherTable; g_def.table = g_defTable;
    Run(11, 12, false, false, 1); Run(11, 12, true, false, 1); Run(11, 12, false, true, 0); Run(0, 12, false, false, 1); Run(11, 0, false, false, 1); Run(0, 0, false, false, 0);
    if (g_faults) return 1;
    printf("00558770_TEST PASS\n"); return 0;
}
