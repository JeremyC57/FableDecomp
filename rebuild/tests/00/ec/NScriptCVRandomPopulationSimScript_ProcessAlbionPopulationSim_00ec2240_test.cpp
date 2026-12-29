// Behaviour test for 0x00EC2240 CV_RandomPopulationSimScript::ProcessAlbionPopulationSim(): a loop of script frames; a loaded region is looked up as REGION_<NAME> and its three maxima are copied.
// Drawn cases: every region, the bounty quest on or off, unknown names, definitions with one, two, three or no zero, the script ending at any of its checks. Links the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_log[4096]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
// CCharString is a pointer to its text object, 0 for the empty text
struct Text { char* Chars; long Length; char Buffer[64]; }; static int g_strings;
static Text* NewText(const char* text) { ++g_strings; if (!*text) return 0; Text* t = (Text*)malloc(sizeof(Text)); t->Chars = t->Buffer; strcpy(t->Buffer, text); t->Length = strlen(text); return t; }
static const char* S(Text* const* self) { return *self ? (*self)->Chars : ""; }
static Text** g_at[32]; static void* Born(Text** self) { for (int i = 0; i < 32; ++i) if (!g_at[i]) { g_at[i] = self; return self; } exit(1); }   // where the living strings are
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); *self = NewText(text); return Born(self); }
extern "C" void __fastcall FreeString(Text** self) { int i = 0; while (i < 32 && g_at[i] != self) ++i; CHECK(i < 32); if (i == 32) return; g_at[i] = 0; free(*self); *self = (Text*)1; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
extern "C" void* __fastcall CopyString(Text** self, void*, Text** from) { *self = NewText(S(from)); return Born(self); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
static char g_manager[8]; static void* g_current = g_manager; extern "C" void* __fastcall GetManager() { return g_current; }
#pragma comment(linker, "/alternatename:?Get@CScriptDefinitionManager@@SIAAV1@XZ=@GetManager@0")
static void LogS(const char* what, const char* text) { char t[80]; sprintf(t, "%s-%s", what, text); Log(t); }
extern "C" void* __fastcall EmptyString(Text** self) { *self = NewText(""); return Born(self); }
extern "C" void* __fastcall UpperString(Text** self, void*, Text** result) { *result = NewText(S(self)); if (*result) strupr((*result)->Chars); return Born(result); }
extern "C" void* __fastcall AddStrings(Text** result, Text** a, Text** b) { char t[64]; sprintf(t, "%s%s", S(a), S(b)); *result = NewText(t); return Born(result); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyString@4")
#pragma comment(linker, "/alternatename:?GetAsUpperCase@CCharString@@QBE?AV1@XZ=@UpperString@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@AddStrings@12")
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void* g_defTable[4]; static char g_def[0x60]; static void __fastcall DeleteDefinition(void* d) { CHECK(d == g_def); Log("gone"); }
static bool g_known; extern "C" void** __fastcall FindDefinition(void* manager, void*, void** result, Text** name) { CHECK(manager == g_current); LogS("find", S(name)); *result = g_known ? g_def : 0; if (g_known) ++At<long>(g_def, 4); return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@FindDefinition@16")
static char g_self[0x90]; static void* g_gameTable[300]; static void* g_game[1]; static int g_checks, g_end; static bool g_loaded, g_bounty; static const char* g_region;
extern "C" bool __fastcall Ends(void* self) { CHECK(self == g_self); Log("?"); return ++g_checks == g_end; }
extern "C" void __fastcall SetRegion(void* self, void*, Text** region) { CHECK(self == g_self); LogS("region", S(region)); }
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@Ends@4")
#pragma comment(linker, "/alternatename:?SetCurrentPopulationRegionFromRegionName@CV_RandomPopulationSimScript@NScript@@QAEXAAVCCharString@@@Z=@SetRegion@12")
static void __fastcall NewFrame(void* game) { CHECK(game == g_game); Log("frame"); }
static bool __fastcall RegionLoaded(void* game, void*, Text** region) { CHECK(game == g_game); Log("loaded"); if (g_loaded) { FreeString(region); *region = NewText(g_region); Born(region); } return g_loaded; }
static bool __fastcall QuestActive(void* game, void*, Text** quest) { CHECK(game == g_game); LogS("quest", S(quest)); return g_bounty; }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ProcessAlbionPopulationSim@CV_RandomPopulationSimScript@NScript@@QAEXXZ")
static char g_want[4096]; static int g_wantChecks; static void Want(const char* what, const char* text = "") { strcat(g_want, what); strcat(g_want, text); strcat(g_want, " "); }
static bool WantEnd() { Want("?"); return ++g_wantChecks == g_end; }
static const char* const g_regions[] = { "OakVale", "GreatwoodEntrance", "GreatwoodLake", "Fisherman", "", "Greatwood" };
static const char* const g_uppers[] = { "OAKVALE", "GREATWOODENTRANCE", "GREATWOODLAKE", "FISHERMAN", "", "GREATWOOD" };
// one frame of the loop; true when the script ends in it
static bool WantFrame(int region, char* self, long others)
{
    Want("loaded"); if (!g_loaded) return false; if (WantEnd()) return true; Want("quest-Q_BountyHunt"); bool closed = false;
    if (g_bounty) { if (WantEnd()) return true; if (region >= 1 && region <= 3) { if (WantEnd()) return true; closed = true; } }
    At<bool>(self, 0x58) = false; if (closed) return false; Want("find-REGION_", g_uppers[region]); if (!g_known) return false; const char* last = others ? 0 : "gone"; bool end = WantEnd();
    if (!end) { Want("region-", g_regions[region]); long* max = &At<long>(self, 0x78); bool none = true; for (int k = 0; k < 3; ++k) if ((max[k] = At<long>(g_def, 0x3C + 4 * k)) != 0) none = false; end = WantEnd(); if (!end) At<bool>(self, 0x58) = !none; }
    if (last) Want(last); return end;
}
int main()
{
    int i, k; for (i = 0; i < 4; ++i) g_defTable[i] = (void*)Wrong; g_defTable[1] = (void*)DeleteDefinition; for (i = 0; i < 300; ++i) g_gameTable[i] = (void*)Wrong; g_gameTable[7] = (void*)NewFrame; g_gameTable[22] = (void*)RegionLoaded; g_gameTable[284] = (void*)QuestActive; g_game[0] = g_gameTable;
    for (i = 0; i < 6 * 2 * 2 * 2 * 2 * 8; ++i) for (int end = 1; end <= 12; ++end) {
        int n = i, region = n % 6; n /= 6; g_loaded = n & 1; g_bounty = (n & 2) != 0; g_known = (n & 4) != 0; long others = n >> 3 & 1; int maxima = n >> 4;
        g_region = g_regions[region]; g_end = end; memset(g_def, 0x11, sizeof g_def); At<void*>(g_def, 0) = g_defTable; At<long>(g_def, 4) = others; for (k = 0; k < 3; ++k) At<long>(g_def, 0x3C + 4 * k) = maxima & 1 << k ? 7 + k : 0;
        memset(g_self, 0x33, sizeof g_self); At<void*>(g_self, 0x40) = g_game; At<bool>(g_self, 0x58) = true; char after[0x90]; memcpy(after, g_self, sizeof after); g_checks = g_wantChecks = 0; g_want[0] = 0;
        while (!WantEnd()) { if (WantFrame(region, after, others)) break; Want("frame"); }
        Function(g_self); EXPECT(g_want); CHECK(g_strings == 0 && g_checks == g_wantChecks && At<long>(g_def, 4) == others && !memcmp(after, g_self, sizeof after)); if (g_fails > 6) return printf("00ec2240_TEST FAIL\n"), 1;
    }
    printf(g_fails ? "00ec2240_TEST FAIL\n" : "00ec2240_TEST PASS\n");
    return g_fails ? 1 : 0;
}
