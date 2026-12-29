// Behaviour test for CTCInventoryStats::AddHeroAbility 0x005D64DD, linked with the row's object: a tick slider for one ability with its name, its place (0, the present height), its
// level + 1 of its highest level + 1, its colour and the level that the hero could pay for. An ability that he has not (level -1) is shown with the alpha 100. The slider goes to
// the parent through one counted pointer and the height goes down by 30.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
struct SState { unsigned long changeFlag; long changeType; float x, y, zoomX, zoomY; unsigned long colour; float update; bool linear; };              // CUIState
struct SNode { long colour; SNode* parent; SNode* left; SNode* right; unsigned long key; SState state; };                                             // node of map<unsigned long, CUIState>
struct SMap { SNode* header; unsigned long count; char compare; };
struct SComponent { void** table; int destroyed; };
struct SEntry { long type; void* component; };                                                    // pair<ETCInterfaceType, CTCBase*>
static union { char bytes[0x60]; unsigned long words[0x18]; } g_thing; static struct { void* table; void* thing; long fill[0x40]; } g_stats; static long g_experience[4], g_hero[4], g_abilities[4], g_other[4], g_manager[4];
static int g_faults, g_wide; static char g_log[1024]; static bool g_keep; static SComponent g_parent, g_made; static int g_count; static SPointer g_kept; static int g_keptCount; static char g_pool[8][16]; static int g_live[8], g_news;
static SNode g_nodes[4]; static SMap g_states; static long g_level;
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
static void Log(const char* text) { if (strlen(g_log) + strlen(text) + 2 < sizeof g_log) { strcat(g_log, text); strcat(g_log, ";"); } else Check(false, "the log is full"); }
void* __cdecl operator new(size_t size) { if (g_news == 8 || size != 12) { Check(false, "operator new"); exit(1); } g_live[g_news] = 1; memset(g_pool[g_news], 0x5a, 16); return g_pool[g_news++]; }
void __cdecl operator delete(void* block)
{
    int i = 0; while (i < g_news && g_pool[i] != block) ++i;
    Check(i < g_news && g_live[i] == 1, "a block that was not made here, or is freed twice"); if (i < g_news) g_live[i] = 0;
}
extern "C" bool __fastcall BitTest(const unsigned long* self, int, unsigned type) { Check(self == &g_thing.words[8] && type < 274, "bitset::test"); return (self[type / 32] >> (type % 32) & 1) != 0; }
extern "C" void* __fastcall Instance() { return g_manager; }
extern "C" void* __fastcall AbilityName(void* self, int, void* result, long ability) { Check(self == g_experience && ability == 17, "GetExperienceAbilityName"); *(const char**)result = "NAME"; ++g_wide; return result; }
extern "C" void __fastcall WideDrop(const char* const* self) { Check(!strcmp(*self, "NAME"), "the name"); --g_wide; }
extern "C" void* __fastcall AbilityColour(void* self, int, float* result, long ability) { Check(self == g_experience && ability == 17, "GetExperienceAbilityColour"); for (int i = 0; i < 4; ++i) result[i] = 0.25f * (i + 1); return result; }
extern "C" long __fastcall AbilityLevel(void* self, int, long ability) { Check(self == g_abilities && ability == 17, "GetAbilityLevel"); return g_level; }
extern "C" long __fastcall AbilityMaximum(void* self, int, long ability) { Check(self == g_abilities && ability == 17, "GetAbilityMaximumLevel"); return 7; }
extern "C" long __fastcall PossibleAmount(void* self, int, long ability, float* rest) { Check(self == g_hero && ability == 17 && *rest == 0.0f, "GetAbilityPossibleLevelUpAmount"); *rest = 0.375f; return 2; }
extern "C" void* __fastcall TickSlider(void* self, int, const char* const* name, const long* place, long level, long maximum, const float* colour, float possible, float width, unsigned long a, unsigned long b, const float* back, float height)
{
    char t[200]; Check(self == g_manager && g_count == 0, "CreateTickSlider"); ++g_count;
    sprintf(t, "%s at %ld %ld: %ld of %ld, %g %g %g %g, %.9g %.9g %lu %lu, %g %g %g %g, %.9g", *name, place[0], place[1], level, maximum, colour[0], colour[1], colour[2], colour[3], possible, width, a & 0xff, b & 0xff, back[0], back[1], back[2], back[3], height);
    Log(t); g_made.destroyed = 0; return &g_made;
}
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); exit(1); }
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check(self == &g_made && flag == 1, "slot 0"); ++g_made.destroyed; return self; }
static SMap* __fastcall GetStates(void* self) { Check(self == &g_made, "GetStates"); Log("states"); return &g_states; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    Check(self == &g_parent && child->data == &g_made && child->info != 0 && child->info->references == 1 && child->info->data == &g_made && g_keptCount == 0, "AddChild"); Log("add");
    if (g_keep) { g_kept = *child; ++g_kept.info->references; ++g_keptCount; }
}
extern "C" SNode* __fastcall LowerBound(const SMap* self, int, const unsigned long* key)
{
    Check(self == &g_states, "_M_lower_bound"); SNode* found = self->header; for (SNode* n = self->header->parent; n; ) if (n->key < *key) n = n->right; else { found = n; n = n->left; } return found;
}
extern "C" void* __fastcall NoInsert(void*, int, void*, void*, const void*) { printf("FAIL a state is inserted although state 0 is there\n"); exit(1); return 0; }
extern "C" void* __fastcall NoState(void*) { return NoInsert(0, 0, 0, 0, 0); }
extern "C" void* __fastcall NoStateCopy(void*, int, const void*) { return NoInsert(0, 0, 0, 0, 0); }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@BitTest@12")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideDrop@4")
#pragma comment(linker, "/alternatename:?GetExperienceAbilityName@CTCInventoryExperience@@QAE?AVCWideString@@J@Z=@AbilityName@16")
#pragma comment(linker, "/alternatename:?GetExperienceAbilityColour@CTCInventoryExperience@@QAE?AVCRGBFloatColour@@W4EHeroAbility@@@Z=@AbilityColour@16")
#pragma comment(linker, "/alternatename:?GetAbilityLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z=@AbilityLevel@12")
#pragma comment(linker, "/alternatename:?GetAbilityMaximumLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z=@AbilityMaximum@12")
#pragma comment(linker, "/alternatename:?GetAbilityPossibleLevelUpAmount@CTCHeroExperience@@QAEJW4EHeroAbility@@AAM@Z=@PossibleAmount@16")
#pragma comment(linker, "/alternatename:?CreateTickSlider@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@ABVC2DCoordI@@JJABVCRGBFloatColour@@MM_N32M@Z=@TickSlider@52")
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@ABK@Z=@LowerBound@12")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z=@NoInsert@20")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@XZ=@NoState@4")
#pragma comment(linker, "/alternatename:??0CUIState@NUISystem@@QAE@ABV01@@Z=@NoStateCopy@12")
extern "C" void __fastcall AddAbility(void* self, int, void* parent, long ability, float* height);
#pragma comment(linker, "/alternatename:@AddAbility@20=?AddHeroAbility@CTCInventoryStats@@QAEXPAVCComponent@NUISystem@@W4EHeroAbility@@AAM@Z")

static void Run(long level, float height, bool keep, const char* log)
{
    float y = height; g_log[0] = 0; g_news = g_count = g_keptCount = 0; g_keep = keep; g_level = level; memset(g_nodes, 0, sizeof g_nodes); SNode* h = &g_nodes[0]; SNode* n = g_nodes; g_states.header = h; g_states.count = 3;
    h->parent = &n[2]; h->left = &n[1]; h->right = &n[3]; n[2].parent = h; n[2].left = &n[1]; n[2].right = &n[3]; n[2].key = 2; n[1].parent = n[3].parent = &n[2]; n[3].key = 7; for (int i = 0; i < 4; ++i) memset(&n[i].state, 0x11, sizeof(SState));
    static SNode was[4]; memcpy(was, g_nodes, sizeof was); if (level == -1) was[1].state.colour = 0x64111111UL;
    AddAbility(&g_stats, 0, &g_parent, 17, &y);
    if (strcmp(g_log, log)) { printf("FAIL the calls\n  %s\n  %s\n", g_log, log); ++g_faults; }
    Check(y == height + 30.0f && g_wide == 0 && g_news == 1 && !memcmp(was, g_nodes, sizeof was), "the height, the name and the alpha of state 0");
    if (keep) { Check(g_keptCount == 1 && g_live[0] == 1 && g_kept.info->references == 1 && g_made.destroyed == 0, "the parent holds the only reference"); if (g_faults) return; g_kept.info->destroy(g_kept.data); Check(g_made.destroyed == 1, "the delete function"); operator delete(g_kept.info); }
    else Check(g_live[0] == 0 && g_made.destroyed == 1, "nobody keeps it: destroyed once, the count block freed once");
}
int main()
{
    static void *made[160], *parent[160]; for (int i = 0; i < 160; ++i) made[i] = parent[i] = (void*)OtherSlot; made[0] = (void*)Destroy; made[0x148 / 4] = (void*)GetStates; parent[0xec / 4] = (void*)AddChild; g_parent.table = parent; g_made.table = made;
    static SEntry entry[8] = { { 0x11, g_other }, { 0x15, g_other }, { 0x16, g_experience }, { 0x67, g_other }, { 0x68, g_hero }, { 0x6e, g_other }, { 0x6f, g_abilities }, { 0x70, g_other } };
    for (int m = 0; m < 8; ++m) g_thing.words[8 + entry[m].type / 32] |= 1UL << entry[m].type % 32;
    *(SEntry**)&g_thing.bytes[0x44] = entry; *(SEntry**)&g_thing.bytes[0x48] = entry + 8; *(SEntry**)&g_thing.bytes[0x4c] = entry + 8; g_stats.thing = &g_thing;
    Run(3, 40.75f, true, "NAME at 0 40: 4 of 8, 0.25 0.5 0.75 1, 6.375 303 0 0, 0 0 0 1, 73;add;"); Run(-1, -12.5f, false, "NAME at 0 -12: 0 of 8, 0.25 0.5 0.75 1, 2.375 303 0 0, 0 0 0 1, 73;states;add;"); Run(0, 0.0f, false, "NAME at 0 0: 1 of 8, 0.25 0.5 0.75 1, 3.375 303 0 0, 0 0 0 1, 73;add;");
    if (g_faults) return 1;
    printf("005d64dd_TEST PASS\n"); return 0;
}
