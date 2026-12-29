// Links the row's object: CActionTalkBase::SetUpTextAndSpeech: the state of the line is set back, the camera line starts anew for another pair of speakers, the speech or a lip movement starts,
// the times of the line and of the next gesture are worked out, the first attitude and the camera of the line are set and the text is shown (virtual).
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
#pragma comment(linker, "/alternatename:@Row@4=?SetUpTextAndSpeech@CActionTalkBase@NTCScriptedControl@@AAEXXZ")
extern "C" { Vec DefaultTags; long CameraLine; long DefaultTagIndex; unsigned __int64 LastParent, LastTarget; }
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
#pragma comment(linker, "/alternatename:?CameraLine@CActionTalkBase@NTCScriptedControl@@0W4ECameraLine@12@A=_CameraLine")
#pragma comment(linker, "/alternatename:?LastParentUID@CActionTalkBase@NTCScriptedControl@@0_KA=_LastParent")
#pragma comment(linker, "/alternatename:?LastTargetUID@CActionTalkBase@NTCScriptedControl@@0_KA=_LastTarget")
static char g_world[0x40], g_camera[8], g_manager[4], g_bank[4]; static void* g_cameraTable[16]; static bool g_scripted; static long g_next; static float g_duration;
static void* __fastcall Target(const void* self) { CHECK(self == g_self + 0xC); return g_other; }
static void __fastcall DisplayText(void* self) { CHECK(self == g_self); Log("text"); }
static void __fastcall CameraManager(void* self, int, void** result) { CHECK(self == g_camera); *result = g_manager; }
extern "C" void* __fastcall World(const void* self) { CHECK(self == g_script); return g_world; }
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@World@4")
extern "C" bool __fastcall Scripted(const void* self) { CHECK(self == g_manager); return g_scripted; }
#pragma comment(linker, "/alternatename:?IsUsingScriptedCameraMode@CGameCameraManager@@QBE_NXZ=@Scripted@4")
extern "C" long __fastcall NextTag(void* self, int, long current) { CHECK(self == g_self && current == DefaultTagIndex); Log("next"); return g_next; }
#pragma comment(linker, "/alternatename:?GetNextCameraTagIndex@CActionTalkBase@NTCScriptedControl@@IAEJJ@Z=@NextTag@12")
extern "C" float __fastcall Duration(const void* self) { CHECK(self == g_talk); return g_duration; }
#pragma comment(linker, "/alternatename:?GetCurrentSpeechDuration@CTCTalk@@QBEMXZ=@Duration@4")
extern "C" void __fastcall Lips(void* self) { CHECK(self == g_talk); Log("lips"); }
#pragma comment(linker, "/alternatename:?PlayRandomLipMovement@CTCTalk@@QAEXXZ=@Lips@4")
extern "C" long __fastcall Speech(void* self, int, void* bank, long index, bool a, const void* narrator, long layer, bool flat, bool b)
{ CHECK(self == g_talk && bank == g_bank && !a && narrator == g_messages + 0x44 + 0x10 && layer == 0 && b); Log("speech%d%s", index, flat ? "flat" : ""); return 0; }
#pragma comment(linker, "/alternatename:?PlaySpeech@CTCTalk@@QAE?AW4ESpeechPlaybackResult@1@AAVCASoundBank@@J_NABVCCharString@@W4EDialogueLayer@NSpeechGainManager@@11@Z=@Speech@36")
static const unsigned __int64 kParent = 0x500000001ui64, kTarget = 0x600000002ui64;
static void Set(bool talk)
{
    int i; std::memset(g_self, 0x77, sizeof g_self); std::memset(g_script, 0, 8); std::memset(g_parent, 0, 0x80); std::memset(g_other, 0, 0x80); std::memset(g_messages, 0, sizeof g_messages); std::memset(g_talk, 0x55, sizeof g_talk);
    for (i = 0; i < 128; ++i) g_table[i] = g_targetTable[i] = (void*)Wrong;
    At<void*>(g_self, 0) = g_table; At<void*>(g_self, 4) = g_script; At<void*>(g_script, 4) = g_parent; At<void*>(g_self, 0xC) = g_targetTable; g_targetTable[0x12C / 4] = (void*)IsAlive;
    for (i = 0; i < 4; ++i) g_tags[i].Position = 40 + i; DefaultTags = V(g_tags, sizeof g_tags); At<Vec>(g_self, 0x30) = V(g_messages, sizeof g_messages); At<long>(g_self, 0x3C) = 1;
    for (i = 0x14; i < 0x44; i += 0x10) At<Vec>(g_messages, 0x44 + i) = V(g_tags, 0);           // empty, with room
    g_table[6] = (void*)DisplayText; g_targetTable[0x2C / 4] = (void*)Target; At<unsigned __int64>(g_parent, 0x18) = kParent; At<unsigned __int64>(g_other, 0x18) = kTarget; g_alive = true;
    At<long>(g_parent, 0x20) = talk ? 0x8000 : ~0x8000; At<Vec>(g_parent, 0x44) = V(g_map, 24); g_map[0][0] = 3; g_map[1][0] = 15; g_map[1][1] = (long)g_talk; g_map[2][0] = 40;
    LastParent = kParent; LastTarget = kTarget; DefaultTagIndex = 2; CameraLine = 1; g_time = 12.5; g_duration = 2.01f; g_random = 1.01f; g_scripted = false; g_next = 2;
    for (i = 0; i < 16; ++i) g_cameraTable[i] = (void*)Wrong; g_cameraTable[9] = (void*)CameraManager; At<void*>(g_camera, 0) = g_cameraTable; At<void*>(g_world, 0x34) = g_camera;
    At<void*>(g_messages, 0x44) = g_bank; At<long>(g_messages, 0x48) = 7; At<char>(g_self, 0x72) = 0; At<char>(g_self, 0x6F) = 0; At<char>(g_self, 0x70) = 0;
}
static void Pair(bool alive, unsigned __int64 parent, unsigned __int64 target, bool kept)
{
    unsigned __int64 listener = alive ? kTarget : 0;
    Set(false); g_alive = alive; LastParent = parent; LastTarget = target; Row(g_self); EXPECT("text ");
    CHECK(DefaultTagIndex == (kept ? 2 : -1) && CameraLine == (kept ? 1 : 0)); CHECK(LastParent == kParent && LastTarget == listener);
    CHECK(At<long>(g_self, 0x4C) == -1 && At<long>(g_self, 0x50) == -1 && At<long>(g_self, 0x54) == -1 && At<char>(g_self, 0x73) == 0 && At<char>(g_self, 0x8F) == 0);
    CHECK(At<long>(g_self, 0x48) == 0x77777777 && At<long>(g_self, 0x18) == 0x77777777 && At<long>(g_self, 0x5C) == 0x77777777);
}
static void Times(long turns, long gesture, double lasts)
{ CHECK(At<long>(g_self, 0x48) == turns); CHECK(At<long>(g_self, 0x5C) == gesture); CHECK(At<long>(g_self, 0x18) == 0); CHECK(At<double>(g_self, 0x28) == lasts); }
int main()
{
    const unsigned __int64 high = 0x100000000ui64; int p, t, i; float attitude[4] = { 0, 0, 0, 0 };
    const unsigned __int64 ids[8] = { kParent, kTarget, kParent + 1, kTarget + 1, kParent + high * 5, kTarget + high * 5, 0, 1 };
    for (p = 0; p < 8; ++p) for (t = 0; t < 8; ++t) { Pair(true, ids[p], ids[t], p < 2 && t < 2); Pair(false, ids[p], ids[t], (p == 0 || p == 6) && (t == 0 || t == 6)); }
    Set(true); Row(g_self); EXPECT("speech7 text "); Times(76, 46, 2.01f + 0.5f); CHECK(At<char>(g_self, 0x73) == 0 && g_talk[6] == 0x55555555 && At<long>(g_self, 0x50) == -1);
    Set(true); At<char>(g_self, 0x72) = 1; g_duration = 2.0f; g_random = 1.0f; Row(g_self); EXPECT("speech7flat text "); Times(75, 45, 2.5);
    for (i = 0; i > -2; --i) { Set(true); At<long>(g_messages, 0x48) = i; Row(g_self); EXPECT("lips text "); CHECK(At<char>(g_self, 0x73) == 1 && At<double>(g_self, 0x20) == 12.5); }
    Set(true); ((long*)attitude)[1] = 9; At<Vec>(g_messages, 0x44 + 0x14) = V(attitude, 16); Row(g_self); EXPECT("speech7 text "); CHECK(g_talk[6] == 9);
    Set(true); At<Vec>(g_messages, 0x44 + 0x24) = V(attitude, 16); Row(g_self); EXPECT("speech7 text "); CHECK(g_talk[6] == 0x55555555); Times(76, -1, 2.01f + 0.5f); CHECK(At<long>(g_self, 0x50) == 0);
    Set(true); At<char>(g_self, 0x6F) = 1; At<Vec>(g_messages, 0x44 + 0x34) = V(attitude, 16); Row(g_self); EXPECT("speech7 text "); CHECK(At<long>(g_self, 0x54) == 0 && At<char>(g_self, 0x70) == 0);
    Set(true); At<char>(g_self, 0x6F) = 1; Row(g_self); EXPECT("speech7 next text "); CHECK(At<long>(g_self, 0x54) == -1 && At<char>(g_self, 0x70) == 1 && DefaultTagIndex == 2);
    Set(true); At<char>(g_self, 0x6F) = 1; g_scripted = true; g_next = 3; Row(g_self); EXPECT("speech7 next camera43 text "); CHECK(At<char>(g_self, 0x70) == 0 && DefaultTagIndex == 3);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00716b30_TEST PASS\n");
    return 0;
}
