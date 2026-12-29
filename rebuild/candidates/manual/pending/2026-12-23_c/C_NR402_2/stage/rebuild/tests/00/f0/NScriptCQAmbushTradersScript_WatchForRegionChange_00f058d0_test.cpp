// Behaviour test for 0x00F058D0 CQ_AmbushTradersScript::WatchForRegionChange, linked with the row's own object: the thread waits frame by frame for a loaded region, refreshes
// the spies on the three regions and on no other, and ends at each of its questions; the region's string ends once.
#pragma comment(linker, "/alternatename:@Row@8=?WatchForRegionChange@CQ_AmbushTradersScript@NScript@@QAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringNew@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:?RefreshSpyAllegiences@CQ_AmbushTradersScript@NScript@@QAEXXZ=@Refresh@8")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static char g_log[4000]; static int g_live = 0;                             // the order of the calls, and the strings that are alive
static void Log(const char* what) { if (strlen(g_log) + strlen(what) < sizeof(g_log) - 2) strcat(g_log, what); }
static SText g_pool[400]; static int g_used = 0;
static SText* Make(const char* chars) { SText* t = &g_pool[g_used < 399 ? g_used++ : 399]; Text(*t, chars); return t; }
extern "C" SText** __fastcall StringNew(SText** self, int) { ++g_live; *self = 0; return self; }                                  // 0x0099E4B0
extern "C" SText** __fastcall StringText(SText** self, int, const char* chars, long length) { NEED(length == -1); ++g_live; *self = Make(chars); return self; }   // 0x0099EBF0
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_live; *self = *other; return self; }       // 0x0099EC30
extern "C" SText** __fastcall StringAssign(SText** self, int, SText* const* other) { *self = *other; return self; }               // 0x0099EFB0
extern "C" void __fastcall StringEnd(SText** self, int) { --g_live; *self = 0; }                                                 // 0x0099EAE0
static const char* Chars(SText* t) { return t ? t->Chars : "(none)"; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } if (g_live != 0 && !g_line) { printf("live %d\n", g_live); g_line = line; } g_log[0] = 0; g_live = 0; }
struct SInfo { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };                 // CCPPointerInfo
struct SThing { void** Slots; void* Data; SInfo* Info; };                                                   // CScriptThing, 12 bytes
struct SGame { void** Slots; };                                                                             // CGameScriptInterface
static void* g_gameSlots[918]; static void* g_thingSlots[79]; static SGame g_game = { g_gameSlots };
static void Slots() { int i; for (i = 0; i < 918; ++i) g_gameSlots[i] = (void*)Unexpected; for (i = 0; i < 79; ++i) g_thingSlots[i] = (void*)Unexpected; }
static struct { unsigned char Base[0x40]; SGame* Game; void* Data; } g_script; static int g_questions, g_endAt, g_at; static const char* const* g_regions;
extern "C" bool __fastcall Terminating(void* self, int) { NEED(self == &g_script); Log("?"); return ++g_questions >= g_endAt; }     // 0x00CB7940
extern "C" void __fastcall Refresh(void* self, int) { NEED(self == &g_script); Log("R"); }                 // 0x00F05A10
static void __fastcall NewFrame(void* self, int) { NEED(self == &g_game); Log("f"); }
static bool __fastcall RegionLoaded(void* self, int, SText** region)
{
    NEED(self == &g_game && g_live == 1); const char* r = g_regions[g_at]; if (r) ++g_at; else { Log("-"); return false; }
    if (!*r) { Log("-"); return false; }
    *region = strcmp(r, "0") == 0 ? 0 : Make(r); Log("L"); return true;
}
extern "C" void __fastcall Row(void* self, int);
static void Try(const char* const* regions, int endAt, const char* log, int line) { g_regions = regions; g_endAt = endAt; g_questions = g_at = 0; Row(&g_script, 0); Expect(log, line); }
int main()
{
    Slots(); g_gameSlots[7] = (void*)NewFrame; g_gameSlots[22] = (void*)RegionLoaded; g_script.Game = &g_game;
    static const char* const all[] = { "", "", "GibbetWoods", "Oakvale", "DesertedFarm", "BowerstoneJail", "0", "Gibbet", "GibbetWoodsX", 0 };
    Try(all, 1, "?", __LINE__);
    Try(all, 2, "?-f?", __LINE__);
    Try(all, 3, "?-f?-f?", __LINE__);
    Try(all, 4, "?-f?-f?L?", __LINE__);
    Try(all, 5, "?-f?-f?L??", __LINE__);                                    // the end between the region and the refresh
    Try(all, 6, "?-f?-f?L??Rf?", __LINE__);
    Try(all, 8, "?-f?-f?L??Rf?L?f?", __LINE__);                             // another region: no refresh
    Try(all, 20, "?-f?-f?L??Rf?L?f?L??Rf?L??Rf?L?f?L?f?L?f?", __LINE__);    // the two others; no text, a shorter name and a longer one do nothing
    return Done("00f058d0_TEST PASS");
}
