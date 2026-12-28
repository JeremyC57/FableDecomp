import os
T=os.environ['L']+'/v12/uc/test/'
BASE='''#include <stdio.h>
#include <string.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
struct SDef { void** table; long references; long fill[0x68]; };                                  // the UI definition: reference count at +4
struct SComponent { void** table; long fill[0x7f]; };
static int g_faults, g_news, g_frees, g_created, g_destroyed, g_defGone; static char g_pool[16][64]; static int g_live[16];
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\\n", what); ++g_faults; } }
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
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\\n"); ++g_faults; }
static void* g_table[160]; static void* g_otherTable[160]; static void* g_defTable[8];
static void MakeTables()
{
    for (int i = 0; i < 160; ++i) g_table[i] = g_otherTable[i] = (void*)OtherSlot;
    for (int k = 0; k < 8; ++k) g_defTable[k] = (void*)OtherSlot;
    g_table[0] = (void*)Destroy; g_defTable[1] = (void*)DefGone;
}
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
'''
A={}
A['005fb7e0']='''// Behaviour test for CTCInventoryMap::ConstructRegionDescriptionMapKeys 0x005FB7E0, linked with the row's object: the UI definition is looked up and let go again, the
// container component of the console or PC layout is created and given to the parent. A parent that keeps it holds the only reference afterwards; otherwise the component is
// destroyed once, through slot 0 of its class table with flag 1, and its count block is freed once.
'''+BASE+'''static int g_strings, g_wides, g_lookups, g_added; static const char* g_name; static long g_index; static bool g_keep; static SPointer g_kept; static SComponent g_parent; static char g_games[4];
extern "C" void* __fastcall Games() { return g_games; }
extern "C" void** __fastcall MakeString(void** self, int, const char* text, long length) { Check(length == -1, "length of the text"); self[0] = (void*)text; ++g_strings; return self; }
extern "C" void __fastcall DropString(void** self) { Check(self[0] != 0, "a string is destroyed twice"); self[0] = 0; --g_strings; }
extern "C" void** __fastcall MakeWide(void** self) { self[0] = g_games; ++g_wides; return self; }
extern "C" void __fastcall DropWide(void** self) { Check(self[0] == g_games, "a wide string is destroyed twice"); self[0] = 0; --g_wides; }
extern "C" long __fastcall Index(void* self, int, void* const* name, long classIndex) { Check(self == g_games && classIndex == 1 && strcmp((const char*)name[0], "UI_MISC_THINGS_DEF") == 0, "GetGlobalIndexFromClassIndex"); return g_index; }
extern "C" SDef** __fastcall Lookup(void* self, int, SDef** result, long index) { Check(self == g_games && index == g_index, "GetPDefFromGlobalIndex"); ++g_lookups; ++g_def.references; *result = &g_def; return result; }
extern "C" void* __fastcall Create(void* self, int, void* const* name, unsigned char modal) { Check(self == g_manager && modal == 0 && strcmp((const char*)name[0], g_name) == 0, "CreateComponent"); ++g_created; return &g_component[0]; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    Check(self == &g_parent && child->data == &g_component[0] && child->info != 0 && child->info->references == 1 && child->info->data == &g_component[0], "AddChild"); ++g_added;
    if (g_keep) { g_kept = *child; ++g_kept.info->references; }
}
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Games@0")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropString@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@MakeWide@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropWide@4")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@Index@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@Lookup@16")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z=@Create@16")
extern "C" void __fastcall MakeKeys(void* self, int, void* parent, void* region, bool pc);
#pragma comment(linker, "/alternatename:@MakeKeys@20=?ConstructRegionDescriptionMapKeys@CTCInventoryMap@@IAEXPAVCComponent@NUISystem@@AAVCRegion@@_N@Z")

static void Run(bool pc, bool keep, long index, long references)
{
    int map[4] = { 1, 2, 3, 4 }, region[4] = { 5, 6, 7, 8 }; g_name = pc ? "PC_MAP_KEYS_CONTAINER" : "UI_MAP_KEYS_CONTAINER"; g_keep = keep; g_index = index; g_def.references = references;
    g_news = g_frees = g_created = g_destroyed = g_defGone = g_lookups = g_added = 0;
    MakeKeys(map, 0, &g_parent, region, pc);
    Check(g_created == 1 && g_added == 1 && g_news == 1 && g_strings == 0 && g_wides == 0, "number of calls");
    Check(g_lookups == (index > 0) && g_def.references == references && g_defGone == (index > 0 && references == 0), "the definition is let go");
    if (keep) Check(g_kept.info->references == 1 && g_destroyed == 0 && g_frees == 0, "the parent holds the only reference");
    else Check(g_destroyed == 1 && g_frees == 1 && g_live[0] == 0, "nobody keeps it: destroyed once, the count block freed once");
    Check(map[0] == 1 && map[3] == 4 && region[0] == 5 && region[3] == 8, "the menu and the region stay as they are");
}
int main()
{
    MakeTables(); g_otherTable[0xec / 4] = (void*)AddChild; g_component[0].table = g_table; g_parent.table = g_otherTable; g_def.table = g_defTable;
    Run(true, true, 7, 1); Run(false, true, 7, 1); Run(true, false, 7, 0); Run(false, false, 0, 1);
    if (g_faults) return 1;
    printf("005fb7e0_TEST PASS\\n"); return 0;
}
'''
A['005566a0']='''// Behaviour test for NUISystem::CRedefinerList::Initialise 0x005566A0, linked with the row's object: the list initialises its base, notes itself as the redefiner list and,
// if the definition names a warning component, creates it, gives it to the parent, sets its parent, initialises it and hides it at its own position. Without a parent that keeps
// it the component is destroyed once, through slot 0 of its class table with flag 1; the definition is let go in every case.
'''+BASE+'''static SComponent g_list, g_parent; static int g_step; static bool g_keep; static SPointer g_kept; extern "C" { void* g_current; }
static void Step(int from, const char* what) { Check(g_step == from, what); ++g_step; }
extern "C" void __fastcall BaseInitialise(void* self) { Check(self == &g_list && g_current == 0, "CScrollableList::Initialise"); Step(0, "the base first"); }
static SDef** __fastcall LoadDef(void* self, int, SDef** result) { Check(self == &g_list && g_current == &g_list, "LoadAndReturnDef"); Step(1, "the definition"); ++g_def.references; *result = &g_def; return result; }
extern "C" void* __fastcall Create(void* self, int, long definition) { Check(self == g_manager && definition == 77, "CreateComponent"); Step(2, "the component"); ++g_created; return &g_component[0]; }
static void* __fastcall GetParent(void* self) { Check(self == &g_list, "GetParent"); return &g_parent; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    Check(self == &g_parent && child->data == &g_component[0] && child->info != 0 && child->info->references == 1 && child->info->data == &g_component[0], "AddChild"); Step(3, "to the parent");
    if (g_keep) { g_kept = *child; ++g_kept.info->references; }
}
static void __fastcall SetParent(void* self, int, void* parent) { Check(self == &g_component[0] && parent == &g_parent, "SetParent"); Step(4, "the parent"); }
static void __fastcall Initialise(void* self) { Check(self == &g_component[0], "Initialise"); Step(5, "initialise"); }
static float* __fastcall GetPosition(void* self, int, float* result) { Check(self == &g_component[0], "GetPosition"); Step(6, "the position"); result[0] = 3.5f; result[1] = -2.0f; return result; }
extern "C" void __fastcall Hide(void* self, int, void* component, float a, float b, float x, float y, unsigned char flag)
{
    Check(self == &g_list && component == &g_component[0] && a == 0.0f && b == 0.0f && x == 3.5f && y == -2.0f && flag == 0, "HideComponent"); Step(7, "hide");
}
#pragma comment(linker, "/alternatename:?Initialise@CScrollableList@NUISystem@@UAEXXZ=@BaseInitialise@4")
#pragma comment(linker, "/alternatename:?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A=_g_current")
#pragma comment(linker, "/alternatename:?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@J@Z=@Create@12")
#pragma comment(linker, "/alternatename:?HideComponent@CScrollableList@NUISystem@@IAEXPAVCComponent@2@MMVC2DVector@@E@Z=@Hide@32")
extern "C" void __fastcall InitialiseList(void* self);
#pragma comment(linker, "/alternatename:@InitialiseList@4=?Initialise@CRedefinerList@NUISystem@@UAEXXZ")

static void Run(long definition, bool keep, long references)
{
    g_def.references = references; ((long*)&g_def)[0x1a0 / 4] = definition; g_keep = keep; g_current = 0; ((void**)&g_list)[0x188 / 4] = 0;
    g_news = g_frees = g_created = g_destroyed = g_defGone = g_step = 0;
    InitialiseList(&g_list);
    Check(g_current == &g_list && g_def.references == references && g_defGone == (references == 0), "the definition is let go");
    if (!definition) { Check(g_step == 2 && g_news == 0 && ((void**)&g_list)[0x188 / 4] == 0, "no warning component"); return; }
    Check(g_step == 8 && g_news == 1 && ((void**)&g_list)[0x188 / 4] == &g_component[0], "the warning component");
    if (keep) Check(g_kept.info->references == 1 && g_destroyed == 0 && g_frees == 0, "the parent holds the only reference");
    else Check(g_destroyed == 1 && g_frees == 1 && g_live[0] == 0, "nobody keeps it: destroyed once, the count block freed once");
}
int main()
{
    MakeTables(); g_table[0xcc / 4] = (void*)SetParent; g_table[0xac / 4] = (void*)Initialise; g_table[0x40 / 4] = (void*)GetPosition;
    static void* listTable[160]; for (int i = 0; i < 160; ++i) listTable[i] = (void*)OtherSlot; listTable[0x1b0 / 4] = (void*)LoadDef; listTable[0xd0 / 4] = (void*)GetParent;
    g_otherTable[0xec / 4] = (void*)AddChild; g_component[0].table = g_table; g_parent.table = g_otherTable; g_list.table = listTable; g_def.table = g_defTable;
    Run(77, true, 1); Run(77, false, 0); Run(0, true, 1); Run(0, true, 0);
    if (g_faults) return 1;
    printf("005566a0_TEST PASS\\n"); return 0;
}
'''
A['00558770']='''// Behaviour test for NUISystem::CKeyRedefiner::Initialise 0x00558770, linked with the row's object: the base is initialised; the action text and the key text are each created
// once, from the two components that the definition names, put into the child vector, initialised, given their parent and noted in the two members. Afterwards the child vector
// holds the only reference to each; the last owner's release destroys the component through slot 0 of its class table, with flag 1.
'''+BASE+'''struct SVector { SPointer* start; SPointer* finish; SPointer* end; };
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

static void Run(long action, long key, bool hasAction, bool hasKey, long references)
{
    static char old[2]; void** members = (void**)((char*)&g_redefiner + 0x194); SVector* children = (SVector*)((char*)&g_redefiner + 0xb0);
    members[0] = hasAction ? &old[0] : 0; members[1] = hasKey ? &old[1] : 0; children->start = children->finish = g_children; children->end = g_children + 4;
    g_def.references = references; ((long*)&g_def)[0x198 / 4] = action; ((long*)&g_def)[0x19c / 4] = key;
    g_news = g_frees = g_created = g_destroyed = g_defGone = g_based = 0; g_ready[0] = g_ready[1] = g_parented[0] = g_parented[1] = 0;
    InitialiseRedefiner(&g_redefiner);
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
    printf("00558770_TEST PASS\\n"); return 0;
}
'''
for a,s in A.items(): open(T+a+'.cpp','w').write(s)
