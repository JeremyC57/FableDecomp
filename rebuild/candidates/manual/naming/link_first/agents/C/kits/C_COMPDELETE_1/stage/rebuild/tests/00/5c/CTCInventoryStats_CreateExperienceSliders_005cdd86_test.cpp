// Behaviour test for CTCInventoryStats::CreateExperienceSliders 0x005CDD86, linked with the row's object: four level sliders (general, strength, skill, will) with their texts from the
// text bank, their places (0, n * (spacing + 25)), the hero's points as the value and the points now or at the start of the screen as the level, and their colours. Each goes to
// the parent through one counted pointer, and the vector that is returned holds the four in this order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SInfo { long references; void (__fastcall* destroy)(void*); void* data; };                 // CCPPointerInfo
struct SPointer { void* data; SInfo* info; };                                                     // CCountedPointer<CComponent>
struct SComponent { void** table; int destroyed; };
struct SVector { SComponent** start; SComponent** finish; SComponent** end; };
struct SEntry { long type; void* component; };                                                    // pair<ETCInterfaceType, CTCBase*>
static union { char bytes[0x60]; unsigned long words[0x18]; } g_thing; static struct { void* table; void* thing; long fill[0x40]; } g_stats; static long g_experience[0x40], g_hero[0x40], g_other[0x40];
static struct { long fill[5]; void* bank; } g_game; static long g_bank[4], g_manager[4]; static int g_faults, g_strings, g_wide; static char g_log[2048]; static bool g_keep;
static SComponent g_parent, g_made[4]; static int g_count; static SPointer g_kept[4]; static int g_keptCount; static char g_pool[8][16]; static int g_live[8], g_news;
extern "C" { void* g_mainGame = &g_game; }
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
extern "C" void* __fastcall StringMake(void* self, int, const char* text, long length) { Check(length == -1, "the length of a symbol"); *(const char**)self = text; ++g_strings; return self; }
extern "C" void __fastcall StringDrop(void*) { --g_strings; }
extern "C" void* __fastcall GetText(void* self, int, void* result, const char* const* symbol) { Check(self == g_bank, "GetTextBySymbol"); *(const char**)result = *symbol; ++g_wide; return result; }
extern "C" void __fastcall WideDrop(void*) { --g_wide; }
extern "C" long __fastcall StatExperience(void* self, int, long stat) { char t[20]; Check(self == g_hero && stat >= 0 && stat < 3, "GetStatExperience"); sprintf(t, "stat %ld", stat); Log(t); return 1000 + 10 * stat; }
extern "C" long __fastcall OriginalExperience(void* self, int, long which) { char t[20]; Check(self == g_experience && which >= 0 && which < 4, "GetOriginalExperience"); sprintf(t, "original %ld", which); Log(t); return 500 + which; }
extern "C" void* __fastcall LevelSlider(void* self, int, const char* const* text, const long* place, long value, long level, const unsigned long* colour)
{
    char t[120]; Check(self == g_manager && g_count < 4, "CreateLevelSlider"); if (g_count == 4) exit(1); sprintf(t, "%.40s %ld %ld %ld %ld %08lx", *text, place[0], place[1], value, level, *colour); Log(t); g_made[g_count].destroyed = 0; return &g_made[g_count++];
}
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); exit(1); }
static void* __fastcall Destroy(void* self, int, unsigned flag) { Check(self >= &g_made[0] && self < &g_made[4] && flag == 1, "slot 0"); ++((SComponent*)self)->destroyed; return self; }
static void __fastcall AddChild(void* self, int, const SPointer* child)
{
    Check(self == &g_parent && g_count > 0 && child->data == &g_made[g_count - 1] && child->info != 0 && child->info->references == 1 && child->info->data == child->data && g_keptCount < 4, "AddChild"); Log("add");
    if (g_keep) { g_kept[g_keptCount] = *child; ++g_kept[g_keptCount++].info->references; }
}
extern "C" void* __fastcall CopyTrivial(const char* first, const char* last, char* result) { memmove(result, first, last - first); return result + (last - first); }
extern "C" void __fastcall Grow(SVector* self, int, SComponent** position, SComponent* const* value, const void*, size_t count, bool atEnd)
{
    size_t size = self->finish - self->start; Check(position == self->finish && self->finish == self->end && count == 1 && atEnd, "_M_insert_overflow"); size_t length = size ? 2 * size : 1; SComponent* item = *value;
    SComponent** block = (SComponent**)malloc(length * sizeof *block); memcpy(block, self->start, size * sizeof *block); block[size] = item; free(self->start); self->start = block; self->finish = block + size + 1; self->end = block + length;
}
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_mainGame")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@BitTest@12")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDrop@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideDrop@4")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetText@16")
#pragma comment(linker, "/alternatename:?GetStatExperience@CTCHeroExperience@@QBEJW4EHeroExperienceStatCategory@@@Z=@StatExperience@12")
#pragma comment(linker, "/alternatename:?GetOriginalExperience@CTCInventoryExperience@@QAEJJ@Z=@OriginalExperience@12")
#pragma comment(linker, "/alternatename:?CreateLevelSlider@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@ABVC2DCoordI@@JJABVCRGBColour@@@Z=@LevelSlider@28")
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=@CopyTrivial@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@IAEXPAPAVCComponent@NUISystem@@ABQAV34@ABU__true_type@2@I_N@Z=@Grow@28")
extern "C" SVector* __fastcall CreateSliders(void* self, int, SVector* result, void* parent, long spacing, unsigned long current);
#pragma comment(linker, "/alternatename:@CreateSliders@24=?CreateExperienceSliders@CTCInventoryStats@@QAE?AV?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@PAVCComponent@NUISystem@@J_N@Z")

static void Run(long spacing, bool current, bool keep, const char* log)
{
    SVector v = { 0, 0, 0 }; g_log[0] = 0; g_news = g_count = g_keptCount = 0; g_keep = keep;
    Check(CreateSliders(&g_stats, 0, &v, &g_parent, spacing, 0xcccccc00UL | (current ? 1 : 0)) == &v, "the vector that is returned");
    if (strcmp(g_log, log)) { printf("FAIL the calls\n  %s\n  %s\n", g_log, log); ++g_faults; return; }
    Check(g_strings == 0 && g_wide == 0 && g_news == 4 && v.finish == v.start + 4 && v.end >= v.finish, "the texts, the blocks and the size"); if (g_faults) return;
    for (int i = 0; i < 4; ++i)
    {
        Check(v.start[i] == &g_made[i], "the sliders in their order");
        if (keep) { Check(g_live[i] == 1 && g_kept[i].info->references == 1 && g_made[i].destroyed == 0, "the parent holds the only reference"); --g_kept[i].info->references; g_kept[i].info->destroy(g_kept[i].data); Check(g_made[i].destroyed == 1, "the delete function"); operator delete(g_kept[i].info); }
        else Check(g_live[i] == 0 && g_made[i].destroyed == 1, "nobody keeps it: destroyed once, the count block freed once");
    }
    free(v.start);
}
int main()
{
    static void *made[160], *parent[160]; for (int i = 0; i < 160; ++i) made[i] = parent[i] = (void*)OtherSlot; made[0] = (void*)Destroy; parent[0xec / 4] = (void*)AddChild; g_parent.table = parent; for (int k = 0; k < 4; ++k) g_made[k].table = made;
    static SEntry entry[6] = { { 0x11, g_other }, { 0x15, g_other }, { 0x16, g_experience }, { 0x67, g_other }, { 0x68, g_hero }, { 0x6f, g_other } }; for (int m = 0; m < 6; ++m) g_thing.words[8 + entry[m].type / 32] |= 1UL << entry[m].type % 32;
    *(SEntry**)&g_thing.bytes[0x44] = entry; *(SEntry**)&g_thing.bytes[0x48] = entry + 6; *(SEntry**)&g_thing.bytes[0x4c] = entry + 6; g_stats.thing = &g_thing; g_game.bank = g_bank; for (int n = 0; n < 0x40; ++n) g_hero[n] = 9000 + n;
    Run(15, false, true, "original 0;TEXT_GUI_STATS_EXPERIENCE_GENERAL 0 0 9005 500 ff00b400;add;stat 0;original 1;TEXT_GUI_STATS_EXPERIENCE_STRENGTH 0 40 1000 501 ffb40000;add;"
        "stat 1;original 2;TEXT_GUI_STATS_EXPERIENCE_SKILL 0 80 1010 502 ffb4b400;add;stat 2;original 3;TEXT_GUI_STATS_EXPERIENCE_WILL 0 120 1020 503 ff0000b4;add;");
    Run(-20, true, false, "TEXT_GUI_STATS_EXPERIENCE_GENERAL 0 0 9005 9005 ff00b400;add;stat 0;TEXT_GUI_STATS_EXPERIENCE_STRENGTH 0 5 1000 1000 ffb40000;add;"
        "stat 1;TEXT_GUI_STATS_EXPERIENCE_SKILL 0 10 1010 1010 ffb4b400;add;stat 2;TEXT_GUI_STATS_EXPERIENCE_WILL 0 15 1020 1020 ff0000b4;add;");
    if (g_faults) return 1;
    printf("005cdd86_TEST PASS\n"); return 0;
}
