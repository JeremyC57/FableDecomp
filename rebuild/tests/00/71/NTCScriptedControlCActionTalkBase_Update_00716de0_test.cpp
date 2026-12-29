// Links the row's object: CActionTalkBase::Update, one turn of a conversation: both look at each other, the clock of the line starts with its sound, a finished or skipped line leads to the next one
// or ends the action, then the animation tags, the gestures, the attitude tags and the camera tags of the line.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
struct Tag { long Person, Position, Focus, FocusPosition, Zoom, View; };   // CSubtitledMessage::CCameraTag
struct Vec { char *first, *last, *end; };
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?Update@CActionTalkBase@NTCScriptedControl@@UAEXXZ")
extern "C" { Vec DefaultTags; long CameraLine; long DefaultTagIndex; }
#pragma comment(linker, "/alternatename:?DefaultCameraTags@CActionTalkBase@NTCScriptedControl@@0V?$vector@VCCameraTag@CSubtitledMessage@@V?$allocator@VCCameraTag@CSubtitledMessage@@@std@@@std@@A=_DefaultTags")
#pragma comment(linker, "/alternatename:?DefaultCameraTagIndex@CActionTalkBase@NTCScriptedControl@@0JA=_DefaultTagIndex")
extern "C" { char* MainComponent = (char*)0x100000; long ConstantFPS = 30; }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_MainComponent")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_ConstantFPS")
static char g_self[0xA0], g_script[8], g_parent[0x80], g_other[0x80], g_messages[3 * 0x44]; static void* g_table[128]; static void* g_targetTable[128];
static long g_talk[16], g_map[4][2]; static Tag g_tags[4]; static bool g_alive; static float g_random; static double g_time;
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static bool __fastcall IsAlive(const void* self) { CHECK(self == g_self + 0xC); return g_alive; }
extern "C" double __fastcall Time() { return g_time; }
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@Time@0")
extern "C" float __fastcall Random(unsigned long* seed, int, float limit) { CHECK((char*)seed == MainComponent + 0x1613C && limit == 1.7f); return g_random; }
#pragma comment(linker, "/alternatename:?GFFloatRandom@@YIMMPAK@Z=@Random@12")
extern "C" void __fastcall SetUpCamera(void* self, int, const Tag* tag) { CHECK(self == g_self); Log("camera%d", tag->Position); }
#pragma comment(linker, "/alternatename:?SetUpCamera@CActionTalkBase@NTCScriptedControl@@AAEXABVCCameraTag@CSubtitledMessage@@@Z=@SetUpCamera@12")
static Vec V(void* first, int bytes) { Vec v; v.first = (char*)first; v.last = v.first + bytes; v.end = v.last + 8; return v; }
static const Tag* g_moved; static char g_gui[0x100], g_looks[2], g_appearances[2]; static bool g_null, g_overridden, g_inView, g_playing, g_loaded, g_waiting, g_able, g_cameraMoved; static void* g_target; static float g_length; static long g_entry[2] = { 21, 0 };
extern "C" { void* PlayerGui = g_gui; }
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_PlayerGui")
static void* __fastcall Target(const void* self) { CHECK(self == g_self + 0xC); return g_target; }
static bool __fastcall IsNull(const void* self) { CHECK(self == g_self + 0xC); return g_null; }
static void __fastcall Attach(void* self) { CHECK(self == g_self + 0xC); Log("attach"); }
extern "C" float* __fastcall Focal(const void* self, int, float* result, float part) { CHECK(part == 1.0f); result[0] = result[1] = 0; result[2] = (float)((char*)self - g_appearances); return result; }
#pragma comment(linker, "/alternatename:?GetFocalPos@CTCGraphicAppearance@NGraphicAppearance@@QBE?AVC3DVector@@M@Z=@Focal@16")
extern "C" bool __fastcall Overridden(const void* self) { Log("look%d", (char*)self - g_looks); return g_overridden; }
#pragma comment(linker, "/alternatename:?IsOverriddenByParent@CTCLook@@QBE_NXZ=@Overridden@4")
extern "C" void __fastcall LookAt(void* self, int, const float* pos, long how) { CHECK(how == 0xA3); Log("%dat%d", (char*)self - g_looks, (int)pos[2]); }
#pragma comment(linker, "/alternatename:?LookAtPos@CTCLook@@QAEXABVC3DVector@@J@Z=@LookAt@16")
extern "C" bool __fastcall InView(const void* self, int, const float* pos, float range, bool a, bool b) { CHECK(self == g_looks && pos[2] == 1.0f && range == 1.0f / 6.0f && !a && !b); Log("view"); return g_inView; }
#pragma comment(linker, "/alternatename:?IsPosInViewRange@CTCLook@@QBE_NABVC3DVector@@M_N1@Z=@InView@24")
extern "C" bool __fastcall Playing(const void* self) { CHECK(self == g_talk); return g_playing; }
#pragma comment(linker, "/alternatename:?IsSpeechSamplePlaying@CTCTalk@@QBE_NXZ=@Playing@4")
extern "C" bool __fastcall Loaded(const void* self) { CHECK(self == g_talk); return g_loaded; }
#pragma comment(linker, "/alternatename:?IsSpeechSampleLoadedAndPlaying@CTCTalk@@QBE_NXZ=@Loaded@4")
extern "C" void __fastcall Stop(void* self) { CHECK(self == g_talk); Log("stop"); }
#pragma comment(linker, "/alternatename:?StopCurrentSpeech@CTCTalk@@QAEXXZ=@Stop@4")
extern "C" bool __fastcall Waiting(const void* self) { CHECK(self == g_gui + 0x18); Log("waiting"); return g_waiting; }
#pragma comment(linker, "/alternatename:?IsWaitingForClickPast@CSubtitleRenderer@@QBE_NXZ=@Waiting@4")
extern "C" void __fastcall Clear(void* self, int, bool all) { CHECK(self == g_gui + 0x18 && !all); Log("clear"); }
#pragma comment(linker, "/alternatename:?Clear@CSubtitleRenderer@@QAEX_N@Z=@Clear@12")
extern "C" void __fastcall SetUp(void* self) { CHECK(self == g_self); Log("line%d", At<long>(g_self, 0x3C)); }
#pragma comment(linker, "/alternatename:?SetUpTextAndSpeech@CActionTalkBase@NTCScriptedControl@@AAEXXZ=@SetUp@4")
extern "C" bool __fastcall Moved(const void* self, int, const Tag* tag) { CHECK(self == g_self); Log("moved%d", tag->Position); return g_cameraMoved; }
#pragma comment(linker, "/alternatename:?IsCameraToBeSetupDueToMovedSetupPositions@CActionTalkBase@NTCScriptedControl@@ABE_NABVCCameraTag@CSubtitledMessage@@@Z=@Moved@12")
static void* g_action; static bool Quiet(const long* pair) { return pair[0] == 0 && pair[1] == 0; }
extern "C" void* __fastcall ByName(void* self, int, void* creature, const long* name, const long* sound, bool a, bool b, long priority, long last)
{ CHECK(creature == g_parent && Quiet(sound) && !a && !b && last == 0); Log("name%d:%d", *name, priority); return g_action = self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayAnimationWithLookTurning@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N3JJ@Z=@ByName@36")
extern "C" void* __fastcall ByEntry(void* self, int, void* creature, const long* entry, const long* sound, bool a, bool b, long priority, long last)
{ CHECK(creature == g_parent && entry == g_entry && Quiet(sound) && !a && !b && last == 0); Log("entry:%d", priority); return g_action = self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayAnimationWithLookTurning@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@ABVCSoundPair@@_N3JJ@Z=@ByEntry@36")
extern "C" void* __fastcall ByAttitude(void* self, int, void* creature, long attitude, const long* sound, long zero, long priority)
{ CHECK(creature == g_parent && Quiet(sound) && zero == 0); Log("attitude%d:%d", attitude, priority); return g_action = self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayConversationAnimation@@QAE@AAVCThingCreatureBase@@W4EConversationAttitude@@ABVCSoundPair@@JJ@Z=@ByAttitude@28")
extern "C" bool __fastcall SetAction(void* self, int, const void* action) { CHECK(self == g_parent && action == g_action); Log("set"); return true; }
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=@SetAction@12")
extern "C" void __fastcall ActionGone(void* self) { CHECK(self == g_action); Log("gone"); }
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@ActionGone@4")
extern "C" bool __fastcall Able(const void* thing) { CHECK(thing == g_parent); Log("able"); return g_able; }
#pragma comment(linker, "/alternatename:?IsAbleToUseConversationAnimations@NCreatureMode@@YI_NABVCThing@@@Z=@Able@4")
extern "C" float __fastcall Length(const void* self, int, long anim) { CHECK(self == g_parent && anim == 21); return g_length; }
#pragma comment(linker, "/alternatename:?GetAnimDuration@CThingCreatureBase@@QBEMJ@Z=@Length@12")
static int g_strings = 0; static const void* g_string;
extern "C" void* __fastcall MakeString(void* self, int, const char* text, long length) { CHECK(std::strcmp(text, "CONV_GENERAL") == 0 && length == -1); ++g_strings; g_string = self; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
extern "C" void __fastcall FreeString(void* self) { CHECK(self == g_string); --g_strings; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
extern "C" const long* __fastcall RandomAnim(const void* self, int, const void* name, long last) { CHECK(self == g_parent && name == g_string && g_strings == 1); Log("anim%d", last); return g_entry; }
#pragma comment(linker, "/alternatename:?GetRandomAnimFromName@CThingCreatureBase@@QBEABVCAnimationEntry@@ABVCCharString@@J@Z=@RandomAnim@16")
struct Pair { float At; long Value; }; struct CameraPair { float At; Tag Value; };
static Pair g_pairs[2] = { { 0.5f, 31 }, { 0.75f, 32 } }; static CameraPair g_cameras[2]; static long g_otherMap[3][2];
static long& L(int offset) { return At<long>(g_self, offset); }
static char& B(int offset) { return At<char>(g_self, offset); }
static void Set()                                                     // the line runs, nothing is due
{
    int i; std::memset(g_self, 0x77, sizeof g_self); std::memset(g_script, 0, 8); std::memset(g_parent, 0, 0x80); std::memset(g_other, 0, 0x80); std::memset(g_messages, 0, sizeof g_messages); std::memset(g_talk, 0x55, sizeof g_talk);
    for (i = 0; i < 128; ++i) g_table[i] = g_targetTable[i] = (void*)Wrong;
    At<void*>(g_self, 0) = g_table; At<void*>(g_self, 4) = g_script; At<void*>(g_script, 4) = g_parent; At<void*>(g_self, 0xC) = g_targetTable; g_targetTable[0x12C / 4] = (void*)IsAlive;
    for (i = 0; i < 4; ++i) g_tags[i].Position = 40 + i; DefaultTags = V(g_tags, sizeof g_tags); At<Vec>(g_self, 0x30) = V(g_messages, sizeof g_messages); At<long>(g_self, 0x3C) = 1;
    for (i = 0x14; i < 0x44; i += 0x10) At<Vec>(g_messages, 0x44 + i) = V(g_tags, 0);           // empty, with room
    g_targetTable[0x2C / 4] = (void*)Target; g_targetTable[0x134 / 4] = (void*)IsNull; g_targetTable[0x11C / 4] = (void*)Attach; std::memset(g_gui, 0, sizeof g_gui);
    g_alive = g_inView = g_able = true; g_null = g_overridden = g_playing = g_loaded = g_waiting = g_cameraMoved = false; g_target = 0; g_time = 10; g_random = 1.01f; g_length = 0.5f; DefaultTagIndex = -1;
    At<Vec>(g_parent, 0x44) = V(g_map, 24); g_map[0][0] = 3; g_map[1][0] = 15; g_map[1][1] = (long)g_talk; g_map[2][0] = 0x43; g_map[2][1] = (long)g_looks; At<void*>(g_parent, 0x64) = g_appearances;
    At<Vec>(g_other, 0x44) = V(g_otherMap, 24); g_otherMap[0][0] = 3; g_otherMap[1][0] = 0x43; g_otherMap[1][1] = (long)(g_looks + 1); g_otherMap[2][0] = 0x50; At<void*>(g_other, 0x64) = g_appearances + 1;
    At<long>(g_parent, 0x20) = ~0x8000; At<long>(g_parent, 0x28) = ~8; At<long>(g_other, 0x28) = ~8;
    B(9) = 0; L(0x18) = 49; L(0x48) = 100; L(0x4C) = L(0x50) = L(0x54) = L(0x5C) = -1; L(0x58) = 5; L(0x60) = 20; L(0x64) = 0; B(0x70) = 0; B(0x73) = 1; B(0x8F) = 0; At<double>(g_self, 0x20) = 9; At<double>(g_self, 0x28) = 5;
    for (i = 0; i < 2; ++i) { g_cameras[i].At = g_pairs[i].At; g_cameras[i].Value.Position = 60 + i; }
}
static void Talk() { At<long>(g_parent, 0x20) = 0x8000; }
#define RUN(expected) Row(g_self); EXPECT(expected)
int main()
{
    int i;
    Set(); RUN("attach "); CHECK(B(9) == 0 && B(0x71) == 1 && L(0x18) == 50 && L(0x4C) == -1 && L(0x50) == -1 && L(0x54) == -1 && L(0x5C) == -1 && L(0x64) == 0 && L(0x58) == 5 && L(0x60) == 20);
    Set(); g_null = true; RUN("");
    Set(); g_alive = false; RUN("attach "); CHECK(B(9) == 1);
    // both look at each other
    Set(); g_target = g_parent; At<long>(g_parent, 0x28) = 8; RUN("attach ");
    Set(); g_target = g_other; RUN("attach ");
    Set(); g_target = g_other; At<long>(g_parent, 0x28) = 8; RUN("look0 0at1 view attach "); CHECK(B(0x71) == 1);
    Set(); g_target = g_other; At<long>(g_parent, 0x28) = 8; g_overridden = true; g_inView = false; RUN("look0 view attach "); CHECK(B(0x71) == 0);
    Set(); g_target = g_other; At<long>(g_other, 0x28) = 8; RUN("look1 1at0 attach "); CHECK(B(0x71) == 1);
    Set(); g_target = g_other; At<long>(g_other, 0x28) = 8; g_overridden = true; RUN("look1 attach ");
    // the clock of the line
    Set(); B(0x73) = 0; RUN("attach "); CHECK(B(0x73) == 1 && At<double>(g_self, 0x20) == 10 && g_gui[0xFF] == 1 && L(0x18) == 50);
    Set(); B(0x73) = 0; g_gui[0xF6] = 1; Talk(); RUN("attach "); CHECK(B(0x73) == 1 && g_gui[0xFF] == 0 && L(0x18) == 50);
    Set(); B(0x73) = 0; Talk(); g_playing = true; g_time = 99; RUN("attach "); CHECK(B(0x73) == 0 && At<double>(g_self, 0x20) == 9 && g_gui[0xFF] == 0 && L(0x18) == 49);
    Set(); B(0x73) = 0; Talk(); g_playing = g_loaded = true; RUN("attach "); CHECK(B(0x73) == 1 && At<double>(g_self, 0x20) == 10 && L(0x18) == 50);
    // the line is over
    Set(); g_time = 14; RUN("attach ");
    Set(); g_time = 14.5; RUN("attach waiting clear line2 "); CHECK(L(0x3C) == 2 && B(9) == 0);
    Set(); g_time = 14.5; g_waiting = true; RUN("attach waiting "); CHECK(L(0x3C) == 1);
    Set(); B(0x8F) = 1; B(0x73) = 0; g_playing = true; Talk(); g_gui[0xF6] = 1; g_waiting = true; RUN("attach clear stop line2 ");
    Set(); B(0x8F) = 1; L(0x3C) = 2; RUN("attach waiting clear "); CHECK(L(0x3C) == 3 && B(9) == 1);
    // the animation tags
    Set(); At<Vec>(g_messages, 0x44 + 0x24) = V(g_pairs, 16); L(0x50) = 0; L(0x18) = 48; RUN("attach "); CHECK(L(0x50) == 0);
    RUN("attach name31:6 set gone "); CHECK(L(0x50) == 1 && L(0x58) == 6);
    L(0x18) = 80; RUN("attach name32:7 set gone "); CHECK(L(0x50) == -1 && L(0x58) == 7);
    // the gestures
    Set(); L(0x5C) = 2; RUN("attach "); CHECK(L(0x5C) == 1);
    RUN("attach anim20 able entry:5 set gone "); CHECK(L(0x5C) == 46 && L(0x60) == 21 && L(0x58) == 5);
    Set(); L(0x5C) = 0; g_able = false; g_random = 1.0f; RUN("attach anim20 able "); CHECK(L(0x5C) == 45 && L(0x60) == 21);
    Set(); L(0x5C) = 0; g_length = 5.0f / 3; RUN("attach anim20 able entry:5 set gone ");           // 50 turns: just as many as are left
    Set(); L(0x5C) = 0; g_length = 1.7f; RUN("attach anim20 "); CHECK(L(0x5C) == 46);
    Set(); L(0x5C) = 0; g_target = g_other; At<long>(g_parent, 0x28) = 8; g_inView = false; RUN("look0 0at1 view attach "); CHECK(L(0x5C) == 0);
    // the attitude tags
    Set(); At<Vec>(g_messages, 0x44 + 0x14) = V(g_pairs, 16); L(0x4C) = 0; L(0x18) = 48; RUN("attach "); CHECK(L(0x4C) == 0);
    RUN("attach able attitude31:6 set gone "); CHECK(L(0x4C) == 1 && L(0x58) == 6);
    L(0x18) = 80; g_able = false; RUN("attach able "); CHECK(L(0x4C) == -1 && L(0x58) == 7);
    Set(); Talk(); At<Vec>(g_messages, 0x44 + 0x14) = V(g_pairs, 16); L(0x4C) = 1; L(0x18) = 80; RUN("attach "); CHECK(L(0x4C) == -1 && L(0x58) == 5 && g_talk[6] == 32);
    // the camera
    Set(); At<Vec>(g_messages, 0x44 + 0x34) = V(g_cameras, sizeof g_cameras); L(0x54) = 0; L(0x18) = 48; RUN("attach "); CHECK(L(0x54) == 0 && B(0x70) == 1);
    RUN("attach camera60 "); CHECK(L(0x54) == 1);
    RUN("attach moved60 "); CHECK(L(0x54) == 1 && L(0x64) == 0);
    g_cameraMoved = true; RUN("attach moved60 "); CHECK(L(0x64) == 1);
    for (i = 2; i <= 10; ++i) { RUN("attach "); CHECK(L(0x64) == i); }
    RUN("attach camera60 "); CHECK(L(0x64) == 0);
    L(0x18) = 80; DefaultTagIndex = 1; RUN("attach camera61 moved41 "); CHECK(L(0x54) == -1);
    Set(); DefaultTagIndex = 3; RUN("attach moved43 "); CHECK(L(0x64) == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00716de0_TEST PASS\n");
    return 0;
}
