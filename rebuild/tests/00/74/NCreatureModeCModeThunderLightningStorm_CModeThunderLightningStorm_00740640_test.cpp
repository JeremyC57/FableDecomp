// Behaviour test for 0x00740640 the constructor of CModeThunderLightningStorm: the stand mode with the thing, the animation filter (+0x68) with the name and the checksum of LIGHTNING_STORM, three pointers, the rest zero, linked with the row's object.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeStandBase@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeStandBase@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?OnActivate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeThunderLightningStorm@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeStandBase@@UAEXAAVCAnimateThing@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetType@CModeThunderLightningStorm@NCreatureMode@@UBEKXZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??1CModeThunderLightningStorm@NCreatureMode@@UAE@XZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x100]; static char g_thing[4];
static bool Untouched(int from, int to) { for (int at = from; at < to; ++at) if (g_object[at] != 0x5a) return false; return true; }
extern "C" void* __fastcall MakePointer(void* self) { Word("pointer +"); Number((char*)self - g_object); Word("; "); Put(self, 0, (void*)0x11111111); return self; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" void* __fastcall MakeBase(void* self, int, void* thing) { Word(self == g_object && thing == (void*)g_thing ? "base; " : "base?; "); Put(self, 0, (void*)0x22222222); return self; }
#pragma comment(linker, "/alternatename:??0CModeStandBase@@QAE@AAVCThing@@@Z=@MakeBase@12")
struct SText { const char* Text; unsigned long Length; }; static SText g_text; static bool g_empty;
extern "C" void* __fastcall MakeText(SText** self, int, const char* text, long n) { Word("text "); Word(text); Word(" "); Number(n); Word("; "); g_text.Text = text; g_text.Length = 77; *self = g_empty ? 0 : &g_text; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void* __fastcall MakeString(void* self) { Word("string +"); Number((char*)self - g_object); Word("; "); return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@MakeString@4")
extern "C" void* __fastcall Assign(void* self, int, SText** from) { Word("assign +"); Number((char*)self - g_object); Word(*from == (g_empty ? 0 : &g_text) ? "; " : "?; "); return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@Assign@12")
extern "C" void __fastcall DropText(SText** self) { Word(*self == (g_empty ? 0 : &g_text) ? "drop; " : "drop?; "); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
extern "C" { char g_null[1]; }
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null")
extern "C" unsigned long __fastcall Checksum(unsigned long start, const void* text, unsigned long n) { Word("checksum "); Number(start); Word(g_empty ? text == g_null ? " empty " : " empty? " : text == g_text.Text ? " text " : " text? "); Number(n); Word("; "); return 0x12345678; }
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=@Checksum@12")
extern "C" const void* g_class[];
#pragma comment(linker, "/alternatename:_g_class=??_7CModeThunderLightningStorm@NCreatureMode@@6B@")
extern "C" const void* g_filter[];
#pragma comment(linker, "/alternatename:_g_filter=??_7CAnimFilterOfGroup@@6B@")
extern "C" const void* g_pointer[];
#pragma comment(linker, "/alternatename:_g_pointer=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void* __fastcall Make(void* self, int, void* thing);
#pragma comment(linker, "/alternatename:@Make@12=??0CModeThunderLightningStorm@NCreatureMode@@QAE@AAVCThing@@@Z")

int main()
{
    memset(g_object, 0x5a, sizeof g_object); Dirty();
    for (int round = 0; round < 2; ++round) {
        memset(g_object, 0x5a, sizeof g_object); g_words[0] = 0; g_empty = round == 1; Dirty();
        CHECK(Make(g_object, 0, g_thing) == (void*)g_object);
        CHECK(strcmp(g_words, round ? "base; text LIGHTNING_STORM -1; string +108; assign +108; checksum 0 empty 0; drop; pointer +140; pointer +148; pointer +156; " : "base; text LIGHTNING_STORM -1; string +108; assign +108; checksum 0 text 77; drop; pointer +140; pointer +148; pointer +156; ") == 0);
        CHECK(AT(const void*, g_object, 0) == (const void*)g_class && AT(const void*, g_object, 0x68) == (const void*)g_filter && AT(unsigned long, g_object, 0x70) == 0x12345678);
        CHECK(AT(const void*, g_object, 0x8c) == (const void*)g_pointer && AT(const void*, g_object, 0x94) == (const void*)g_pointer && AT(const void*, g_object, 0x9c) == (const void*)g_pointer);
        for (int at = 0x74; at < 0x8c; at += 4) CHECK(AT(long, g_object, at) == 0);
        for (int to = 0xa4; to < 0xb4; to += 4) CHECK(AT(long, g_object, to) == 0);
        CHECK(Untouched(4, 0x68) && Untouched(0x6c, 0x70) && Untouched(0x90, 0x94) && Untouched(0x98, 0x9c) && Untouched(0xa0, 0xa4) && Untouched(0xb4, 0x100));
    }
    puts("00740640_TEST PASS");
    return 0;
}
