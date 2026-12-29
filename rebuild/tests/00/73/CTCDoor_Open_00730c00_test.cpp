// Links the row's object: CTCDoor::Open. The row is taken in as source, for the name of SDoorOpenAnim holds a number made from the path of its file; everything that the row calls is stood in for here.
// The flags of the door, the sound, the animation of the appearance definition, the navigation, the targeting and the collision mesh of the definition are set, the mesh only if the argument is true.
#include "../src/compiled/00/73/CTCDoor_Open_00730c00.cpp"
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
extern "C" void __fastcall Row(void* self, int, bool physics);
#pragma comment(linker, "/alternatename:@Row@12=?Open@CTCDoor@@IAEX_N@Z")
static long g_map[6][2];                                               // the components of the thing: type and pointer, sorted
static char g_door[0x28], g_thing[0x80], g_def[0x40], g_base[0x20], g_appearance[0x40], g_targeted[0x20], g_navigation[4], g_complex[4], g_animate[4], g_physics[4], g_manager[4];
static void *g_defTable[16], *g_physicsTable[128]; static long g_index = 17, g_entry[2] = { 77, 0 }; static int g_strings = 0;
extern "C" void* NoGroupTable[];
#pragma comment(linker, "/alternatename:_NoGroupTable=??_7CAnimFilterNoGroup@@6B@")
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
extern "C" void* __fastcall MakeString(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
extern "C" void __fastcall FreeString(const char** self) { --g_strings; *self = "freed"; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
namespace { const CCharString SDoorOpenAnim("open"); }
extern "C" void* __fastcall Animation(void* self) { CHECK(self == g_complex); return g_animate; }
#pragma comment(linker, "/alternatename:?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ=@Animation@4")
extern "C" void __fastcall Sound(void* self, int, const char** text) { CHECK(self == g_door && At<char>(g_door, 0x12) == 1 && At<char>(g_door, 0x13) == 0); Log("%s", *text); }
#pragma comment(linker, "/alternatename:?PlaySoundW@CTCDoor@@IAEXABVCCharString@@@Z=@Sound@12")
static const long* __fastcall Find(const void* self, int, const char** text) { CHECK(self == g_base); Log("%s", *text); return &g_index; }
extern "C" void** __fastcall Definition(void* self, int, void** result, long index) { CHECK(self == g_manager && index == 17); *result = g_appearance; ++At<long>(g_appearance, 4); return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@Definition@16")
static void __fastcall Gone(void* self) { Log(self == g_base ? "basegone" : self == g_appearance ? "gone" : "wrong"); }
extern "C" const long* __fastcall GetAnim(const void* self, int, const char** text, long zero, void** filter) { CHECK(self == g_appearance + 0x34 && zero == 0); CHECK(*filter == (void*)NoGroupTable); Log("%s", *text); return g_entry; }
#pragma comment(linker, "/alternatename:?GetAnim@CAnimationSet@@QBEABVCAnimationEntry@@ABVCCharString@@JABVCAnimFilterBase@@@Z=@GetAnim@20")
static void* g_init;
extern "C" void __fastcall Init(void* self, int, unsigned char type, unsigned long flags, long anim, long mode, bool looping, unsigned long more, long priority)
{ g_init = self; CHECK(type == 6 && flags == 0 && anim == 77 && mode == 1 && !looping && more == 0 && priority == 100); At<long>(self, 0) = 4321; }
#pragma comment(linker, "/alternatename:?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z=@Init@36")
extern "C" void __fastcall SetMain(void* self, int, const void* init, long one, long zero) { CHECK(self == g_animate && init == g_init && At<long>(init, 0) == 4321 && one == 1 && zero == 0); CHECK(At<long>(init, 0x18) == 0 && At<long>(init, 0x1C) == 0); Log("anim"); }
#pragma comment(linker, "/alternatename:?SetMainAnim@CAnimateThing@@QAEXABVCAnimInit@@JJ@Z=@SetMain@20")
extern "C" void __fastcall Blocking(void* self, int, bool on) { CHECK(self == g_navigation); Log("blocking%d", on); }
#pragma comment(linker, "/alternatename:?SetAsBlockingNavigation@CTCSwitchableNavigation@@QAEX_N@Z=@Blocking@12")
static void __fastcall Mesh(void* self, int, long mesh) { CHECK(self == g_physics); Log("mesh%d", mesh); }
extern "C" void __fastcall Update(void* self, int, bool on) { CHECK(self == g_thing && on); Log("update"); }
#pragma comment(linker, "/alternatename:?SetForceFrameUpdate@CThing@@QAEX_N@Z=@Update@12")
static bool g_mesh;
static void Set(long references)
{
    int i; for (i = 0; i < 16; ++i) g_defTable[i] = (void*)Wrong; for (i = 0; i < 128; ++i) g_physicsTable[i] = (void*)Wrong; g_defTable[1] = (void*)Gone; g_defTable[14] = (void*)Find; g_physicsTable[0x154 / 4] = (void*)Mesh;
    At<char>(g_door, 0x12) = At<char>(g_door, 0x13) = 7; At<void*>(g_door, 4) = g_thing; At<void*>(g_door, 0x20) = g_def; At<long>(g_def, 48) = 55; At<long>(g_def, 52) = 66;
    At<long>(g_thing, 0x20) = 1 << 9; At<long>(g_thing, 0x24) = 0; At<long>(g_thing, 0x28) = 1 << 26; At<long>(g_thing, 0x2C) = 1 << 25; At<void*>(g_thing, 0x44) = g_map; At<void*>(g_thing, 0x48) = g_map + 5; At<void*>(g_thing, 0x4C) = g_map + 5;
    g_map[0][0] = 5; g_map[1][0] = 9; g_map[1][1] = (long)g_targeted; g_map[2][0] = 0x5A; g_map[2][1] = (long)g_complex; g_map[3][0] = 0x79; g_map[3][1] = (long)g_navigation; g_map[4][0] = 0x90;
    At<void*>(g_thing, 0x60) = g_physics; At<void*>(g_physics, 0) = g_physicsTable; At<void*>(g_thing, 0x70) = g_base; At<void*>(g_base, 0) = g_defTable; At<long>(g_base, 4) = references; At<void*>(g_base, 0x1C) = g_manager;
    At<void*>(g_appearance, 0) = g_defTable; At<long>(g_appearance, 4) = references; At<char>(g_targeted, 0x10) = 9;
}
static void Try(const char* expected, long references = 5)
{ int strings = g_strings; Row(g_door, 0, g_mesh); EXPECT(expected); CHECK(At<long>(g_base, 4) == references && At<long>(g_appearance, 4) == references && g_strings == strings); CHECK(At<char>(g_door, 0x12) == 1 && At<char>(g_door, 0x13) == 0); }
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterNoGroup@@UBEPAVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:??RCAnimFilterNoGroup@@UBE_NABVCAnimationEntry@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SDoorOpenAnim@?A0x613eba64@@3VCCharString@@B=_Never")
int main()
{
    g_mesh = true; Set(5); Try("DOOR_OPEN CAppearanceDef open anim blocking0 mesh55 update "); CHECK(At<char>(g_targeted, 0x10) == 0);
    Set(0); Try("DOOR_OPEN basegone CAppearanceDef open anim blocking0 mesh55 update gone ", 0);
    Set(5); At<long>(g_thing, 0x2C) = ~(1 << 25); Try("DOOR_OPEN CAppearanceDef open anim mesh55 update "); CHECK(At<char>(g_targeted, 0x10) == 0);
    Set(5); At<long>(g_thing, 0x20) = ~(1 << 9); Try("DOOR_OPEN CAppearanceDef open anim blocking0 mesh55 update "); CHECK(At<char>(g_targeted, 0x10) == 9);
    Set(5); At<long>(g_def, 48) = 0; Try("DOOR_OPEN CAppearanceDef open anim blocking0 update ");
    Set(5); At<void*>(g_thing, 0x60) = 0; Try("DOOR_OPEN CAppearanceDef open anim blocking0 update ");
    g_mesh = false; Set(5); Try("DOOR_OPEN CAppearanceDef open anim blocking0 update "); CHECK(At<char>(g_targeted, 0x10) == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00730c00_TEST PASS\n");
    return 0;
}
