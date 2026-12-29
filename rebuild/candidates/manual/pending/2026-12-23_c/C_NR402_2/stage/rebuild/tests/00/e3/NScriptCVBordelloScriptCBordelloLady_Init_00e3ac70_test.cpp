// Behaviour test for 0x00E3AC70 CBordelloLady::Init, linked with the row's own object: the four flags, the name out of the thing's data string, the four orders to the game
// (the information only while there is no nunnery) and the price of each name.
#pragma comment(linker, "/alternatename:@Row@8=?Init@CBordelloLady@CV_BordelloScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@StringAssign@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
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
struct SParent { unsigned char Base[0x4d]; bool BecomeNunnery; unsigned char Rest[8]; };
struct SLady { void* Slots; SGame* Game; SThing Me; SParent* ParentClass; void* PMasterData; bool WalkingDownstairs, PartiedAlready, HaveTalked, Pad; long GoldRequired; bool NoLongerWorking; SText* Name; };
static SLady g_lady; static const char* g_name;
static SText** __fastcall GetDataString(void* self, int, SText** result) { NEED(self == &g_lady.Me); ++g_live; *result = g_name ? Make(g_name) : 0; Log("D"); return result; }
static void __fastcall SetInformation(void* self, int, SThing* t, bool a, bool b, bool c) { NEED(self == &g_game && t == &g_lady.Me && a && !b && !c); Log("I"); }
static void __fastcall SetKillable(void* self, int, SThing* t, bool a, bool b) { NEED(self == &g_game && t == &g_lady.Me && !a && !b); Log("K"); }
static void __fastcall SetCombo(void* self, int, SThing* t, bool a) { NEED(self == &g_game && t == &g_lady.Me && !a); Log("C"); }
static void __fastcall SetMask(void* self, int, SThing* t, SText* const* mask) { NEED(self == &g_game && t == &g_lady.Me && strcmp(Chars(*mask), "OPINION_REACTION_MASK_DONT_SCREAM") == 0); Log("M"); }
extern "C" void __fastcall Row(SLady* self, int);
static void Try(const char* name, long gold, bool nunnery, int line)
{
    static SParent parent; memset(&parent, 1, sizeof(parent)); parent.BecomeNunnery = nunnery; g_name = name;
    memset(&g_lady, 1, sizeof(g_lady)); g_lady.Game = &g_game; g_lady.Me.Slots = g_thingSlots; g_lady.ParentClass = &parent; g_lady.Name = 0; g_lady.GoldRequired = -1;
    Row(&g_lady, 0); Expect(nunnery ? "DKCM" : "DIKCM", line);
    if (g_lady.WalkingDownstairs || g_lady.PartiedAlready || g_lady.HaveTalked || g_lady.NoLongerWorking || !g_lady.Pad || g_lady.GoldRequired != gold || strcmp(Chars(g_lady.Name), name ? name : "(none)") != 0) { if (!g_line) g_line = line; }
}
int main()
{
    Slots(); g_thingSlots[3] = (void*)GetDataString; g_gameSlots[360] = (void*)SetInformation; g_gameSlots[517] = (void*)SetKillable; g_gameSlots[526] = (void*)SetCombo; g_gameSlots[611] = (void*)SetMask;
    Try("POLLY", 50, false, __LINE__); Try("AMELIA", 100, false, __LINE__); Try("LUCREZIA", 200, true, __LINE__); Try("SOPHIA", 1000, false, __LINE__); Try("HEDWIG", 2000, true, __LINE__);
    Try("MAUD", 0, false, __LINE__); Try("POLL", 0, false, __LINE__); Try("polly", 0, true, __LINE__); Try("", 0, false, __LINE__); Try(0, 0, false, __LINE__);
    return Done("00e3ac70_TEST PASS");
}
