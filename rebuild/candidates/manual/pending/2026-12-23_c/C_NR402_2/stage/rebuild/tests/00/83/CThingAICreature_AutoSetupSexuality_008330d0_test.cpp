// Behaviour test for 0x008330D0 CThingAICreature::AutoSetupSexuality, linked with the row's own object: a woman with the interfaces 0x4F and 0xD7 can be courted and married; a
// man when his voice is the one of CTCWife::MarriageEnabledMaleVoice and the roll is below the chance, else both bits go; who can be courted and has no interface 0xD7 gets "CTCWife".
#pragma comment(linker, "/alternatename:@Row@12=?AutoSetupSexuality@CThingAICreature@@QAEXM@Z")
#pragma comment(linker, "/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=@Compare@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddTC@20")
#pragma comment(linker, "/alternatename:?GFFloatRandom@@YIMMPAK@Z=@Random@8")
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CThing@@IBEPAKXZ=@Seed@4")
#pragma comment(linker, "/alternatename:?GetSex@CThingCreatureBase@@QBE?AW4ESex@@XZ=@Sex@4")
#pragma comment(linker, "/alternatename:?MarriageEnabledMaleVoice@CTCWife@@2VCCharString@@B=_g_voice")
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
struct STalk { unsigned char Rest[0x38]; SText* Voice; };                                                   // CTCTalk: DialogueVoice +0x38
struct SEntry { long Type; void* Component; };
struct SCreature { void* Slots; unsigned char Pad04[0x1c]; unsigned long Bits[9]; SEntry* First; SEntry* Last; SEntry* End; long Flags; unsigned char Pad54[0x174]; unsigned char Run[4]; };   // the bit run is at +0x1C8
extern "C" { SText* g_voice; }                                                                              // 0x013BAB2C
extern "C" long __fastcall Compare(const char* a, const char* b) { return strcmp(a, b); }                  // 0x00411570
static SCreature g_me; static int g_sex; static float g_roll; static unsigned long g_seed;
extern "C" int __fastcall Sex(SCreature* self) { NEED(self == &g_me); Log("S"); return g_sex; }             // 0x00661FF0
extern "C" unsigned long* __fastcall Seed(SCreature* self) { NEED(self == &g_me); Log("W"); return &g_seed; }   // 0x004C7AE0
extern "C" float __fastcall Random(float range, unsigned long* seed) { NEED(range == 1.0f && seed == &g_seed); Log("R"); return g_roll; }   // 0x004978A0
extern "C" void* __fastcall AddTC(SCreature* self, int, SText* const* name, bool now, const void* params) { NEED(self == &g_me && strcmp(Chars(*name), "CTCWife") == 0 && !now && params == 0); Log("A"); return 0; }   // 0x004C9D60
extern "C" void __fastcall Row(SCreature* self, int, float chance);
static SEntry g_map[4]; static STalk g_talk, g_wrong;
static void Has(int type) { g_me.Bits[type >> 5] |= 1UL << (type & 31); }
static void Start(int sex, bool a, bool b, bool talk, unsigned char run)
{
    memset(&g_me, 0, sizeof(g_me)); g_sex = sex; if (a) Has(0x4f); if (b) Has(0xd7); if (talk) Has(0xf);
    g_map[0].Type = 3; g_map[0].Component = &g_wrong; g_map[1].Type = 0xf; g_map[1].Component = &g_talk; g_map[2].Type = 0x4f; g_map[2].Component = &g_wrong; g_map[3].Type = 0xd7; g_map[3].Component = &g_wrong;
    g_me.First = g_map; g_me.Last = g_me.End = g_map + 4; g_me.Run[0] = 0xa5; g_me.Run[1] = run; g_me.Run[2] = 0x5a;
}
static void Try(float chance, unsigned char run, const char* log, int line)
{
    Row(&g_me, 0, chance); Expect(log, line);
    if ((g_me.Run[0] != 0xa5 || g_me.Run[1] != run || g_me.Run[2] != 0x5a) && !g_line) { printf("bits %x\n", g_me.Run[1]); g_line = line; }
}
int main()
{
    static SText voice, same, other, shorter; Text(voice, "AM3"); Text(same, "AM3"); Text(other, "AM4"); Text(shorter, "AM"); g_voice = &voice; g_talk.Voice = &same; g_wrong.Voice = &other; g_roll = 0.5f;
    // a woman
    Start(2, true, true, true, 0x00); Try(1.0f, 0x18, "S", __LINE__);
    Start(2, true, false, true, 0x00); Try(1.0f, 0x00, "S", __LINE__);
    Start(2, false, true, true, 0xe7); Try(1.0f, 0xe7, "S", __LINE__);
    Start(2, true, false, true, 0x08); Try(1.0f, 0x08, "SA", __LINE__);                                      // courted already, and no 0xD7
    Start(2, true, false, true, 0x10); Try(1.0f, 0x10, "S", __LINE__);
    // a man
    Start(1, false, false, true, 0x00); Try(0.75f, 0x18, "SSWRA", __LINE__);
    Start(1, false, true, true, 0xe7); Try(0.75f, 0xff, "SSWR", __LINE__);
    Start(1, false, false, true, 0xff); Try(0.5f, 0xe7, "SSWR", __LINE__);                                   // the roll must be below the chance
    Start(1, false, false, true, 0xff); Try(0.25f, 0xe7, "SSWR", __LINE__);
    Start(1, false, false, false, 0xff); Try(1.0f, 0xe7, "SS", __LINE__);                                    // no interface 0xF
    g_talk.Voice = &other; Start(1, false, false, true, 0xff); Try(1.0f, 0xe7, "SS", __LINE__);
    g_talk.Voice = &shorter; Start(1, false, false, true, 0xff); Try(1.0f, 0xe7, "SS", __LINE__);
    g_talk.Voice = 0; Start(1, false, false, true, 0xff); Try(1.0f, 0xe7, "SS", __LINE__);
    g_talk.Voice = &voice; Start(1, false, false, true, 0x00); Try(1.0f, 0x18, "SSWRA", __LINE__);           // the same block
    // neither
    Start(0, true, true, true, 0x00); Try(1.0f, 0x00, "SS", __LINE__);
    Start(0, true, false, true, 0x18); Try(1.0f, 0x18, "SSA", __LINE__);
    return Done("008330d0_TEST PASS");
}
