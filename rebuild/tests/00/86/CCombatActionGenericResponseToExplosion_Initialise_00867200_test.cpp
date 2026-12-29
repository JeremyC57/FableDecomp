// Links the row's object: CCombatAction_GenericResponseToExplosion::Initialise. The hit direction (+0x128) or, if there is none, the facing direction or (1, 0, 0) gives the knockdown to the back, left or right and the new facing;
// then the creature gets the mode of an explosive push with the filter of the animation that follows, and mode 0xD (bed) is taken off.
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
#include <cmath>
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?Initialise@CCombatAction_GenericResponseToExplosion@@UAEXXZ")
static char g_self[0x140], g_thing[0x110], g_other[0x110]; static void* g_table[160];
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static void Component(char* thing, long type, const void* component, bool clean = true)  // the thing has this component and those beside it in the list, or not (0): then the bits of all others are set
{
    static long g_map[5][2]; int i; for (i = 0; i < 9; ++i) At<unsigned long>(thing, 0x20 + 4 * i) = component ? 0 : 0xFFFFFFFF; At<unsigned long>(thing, 0x20 + type / 32 * 4) ^= 1ul << type % 32;
    for (i = 0; i < 5; ++i) { g_map[i][0] = type - 2 + i; g_map[i][1] = (long)(g_table + i); } g_map[2][1] = (long)component; At<void*>(thing, 0x44) = g_map; At<void*>(thing, 0x48) = g_map + 4; At<void*>(thing, 0x4C) = g_map + 5;
}
static void Clear() { int i; std::memset(g_self, 0, sizeof g_self); std::memset(g_thing, 0, sizeof g_thing); std::memset(g_other, 0, sizeof g_other); for (i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; At<void*>(g_self, 0) = g_table; }
extern "C" void* __fastcall Item(const void* self) { return At<void*>(self, 4); }       // the object that an intelligent pointer holds
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
static int g_strings = 0;                                             // how many strings live; a string of this test holds the pointer to its text
extern "C" void* __fastcall MakeString(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
extern "C" void __fastcall FreeString(const char** self) { --g_strings; *self = "freed"; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static char g_attacks[4], g_manager[4], g_player[4], g_explosion[0x20], g_physics[4], g_entry[0x10], g_filter[0x10], g_list[0x20], g_default[0x10]; static float g_facing[3]; static long g_type; static float g_difference; static float g_reset[6]; static int g_blocks;
static long g_components[8][2]; static const long g_name[2] = { (long)"SMASH", 5 }; static float g_angle; static void* g_made; static void* g_pointer; static long g_map2[7][2];
void* operator new(size_t size) { void* p = std::malloc(size); ++g_blocks; CHECK(size == 0x30 || size == 0xC); return p; }
extern "C" { float Zero = 0.001f; unsigned char Cheat; char Null = 0; long Strings[4]; }
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Zero")
#pragma comment(linker, "/alternatename:?GCheatModeEnableRemoveProjectileModeWhenHit@NGlobalConsole@@3_NA=_Cheat")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Null")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_Strings")
extern "C" { long* Defaults[4]; }
#pragma comment(linker, "/alternatename:?RegisteredComponentDefaults@CAnimationEntry@@2V?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@A=_Defaults")
extern "C" void __fastcall Reorient(void* self, int, bool on) { CHECK(self == g_thing && on); Log("reorient"); }
#pragma comment(linker, "/alternatename:?SetBodyReorienterActive@CThingCreatureBase@@QAEX_N@Z=@Reorient@12")
extern "C" void __fastcall Cancel(void* self) { CHECK(self == g_attacks); Log("cancel"); }
#pragma comment(linker, "/alternatename:?CancelAimingWeapon@CTCHeroRangedAttacks@@QAEXXZ=@Cancel@4")
extern "C" void __fastcall Reset(void* self) { CHECK(self == g_attacks); Log("reset"); }
#pragma comment(linker, "/alternatename:?ResetProjectileWeaponMode@CTCHeroRangedAttacks@@QAEXXZ=@Reset@4")
extern "C" void* __fastcall Player(void* self) { CHECK(self == g_thing); return g_player; }
#pragma comment(linker, "/alternatename:?GetPlayer@CThing@@QAEAAVCPlayer@@XZ=@Player@4")
extern "C" void __fastcall PlayerMode(void* self, int, long mode) { CHECK(self == g_player); Log("player-%d", mode); }
#pragma comment(linker, "/alternatename:?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z=@PlayerMode@12")
extern "C" float* __fastcall Normalise(float* self) { double l = std::sqrt((double)self[0] * self[0] + self[1] * self[1] + self[2] * self[2]); int i; CHECK(self == &At<float>(g_self, 0x128)); for (i = 0; i < 3; ++i) self[i] = (float)(self[i] / l); Log("unit"); return self; }
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Normalise@4")
static float* __fastcall Facing(const void* self, int, float* result) { CHECK(self == g_physics); Log("facing"); std::memcpy(result, g_facing, 12); return result; }
static float __fastcall Angle(const void* self) { CHECK(self == g_physics); return 0.375f; }
static void __fastcall ResetSet(void* self, int, const float* set) { CHECK(self == g_physics); std::memcpy(g_reset, set, 24); Log("turn"); }
extern "C" float __fastcall Difference(float from, float to) { CHECK(from == 0.375f); g_angle = to; return g_difference; }
#pragma comment(linker, "/alternatename:?GFGetSignedAngleDifference@@YIMMM@Z=@Difference@8")
extern "C" void __fastcall SetAnimation(void* self, int, const char** name) { CHECK(self == g_self); Log("%s", *name); }
#pragma comment(linker, "/alternatename:?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z=@SetAnimation@12")
extern "C" void __fastcall Base(void* self) { CHECK(self == g_self); Log("base"); }
#pragma comment(linker, "/alternatename:?Initialise@CCombatActionBase@@UAEXXZ=@Base@4")
static long __fastcall Type(const void* self) { CHECK(self == g_explosion); return g_type; }
extern "C" void* __fastcall Current(const void* self) { CHECK(self == g_manager); return g_explosion; }
#pragma comment(linker, "/alternatename:?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ=@Current@4")
extern "C" const void** __fastcall Text(const void* self, int, const void** result, long index) { CHECK(self == Strings); Log("text%d", index); *result = index == 3 ? 0 : g_name; ++g_strings; return result; }
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@Text@16")
extern "C" const void** __fastcall Copy(const void** self, int, const void** other) { *self = *other; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Copy@12")
extern "C" const void** __fastcall Empty(const void** self) { *self = "empty"; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@Empty@4")
extern "C" const void** __fastcall Assign(const void** self, int, const void** other) { CHECK(std::strcmp((const char*)*self, "empty") == 0); *self = *other; return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@Assign@12")
extern "C" unsigned long __fastcall Crc(unsigned long start, const char* text, unsigned long length) { CHECK(start == 0 && std::strlen(text) == length && length == (text == &Null ? 0 : 5)); return length + 0x1234; }
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=@Crc@12")
extern "C" void* __fastcall MakeMode(void* self, int, void* thing) { CHECK(thing == g_thing); g_made = self; std::memset(self, 0x55, 0x30); Log("mode"); return self; }
#pragma comment(linker, "/alternatename:??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z=@MakeMode@12")
extern "C" void* __fastcall MakePointer(void* self) { CHECK(self == (char*)g_made + 0x28); At<void*>(self, 4) = 0; return self; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" void __fastcall SetItem(void* self, int, void* item) { At<void*>(self, 4) = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
extern "C" void* PushTable[1]; extern "C" void* FilterTable[1];
#pragma comment(linker, "/alternatename:_PushTable=??_7CModeExplosiveForcePushed@NCreatureMode@@6B@")
#pragma comment(linker, "/alternatename:_FilterTable=??_7CAnimFilterOfGroup@@6B@")
static const void* g_text; static int g_deleted;
static void* __fastcall Deleted(void* self, int, unsigned int flags) { CHECK(self == g_made && flags == 1); ++g_deleted; return self; }
extern "C" bool __fastcall Add(void* self, int, char* mode, long* counter)
{
    CHECK(self == g_manager && mode == g_made && counter[0] == 1 && (char*)counter[2] == mode); Log("add");
    CHECK(At<void*>(mode, 0) == PushTable && At<void*>(mode, 0x1C) == FilterTable && At<const void*>(mode, 0x20) == g_text && At<long>(mode, 0x24) == (g_text ? 0x1239 : 0x1234) && At<void*>(mode, 0x2C) == g_explosion);
    { void* table[1]; table[0] = (void*)Deleted; At<void*>(mode, 0) = table; g_deleted = 0; ((void (__fastcall*)(void*))counter[1])(mode); CHECK(g_deleted == 1); ((void (__fastcall*)(void*))counter[1])(0); CHECK(g_deleted == 1); }      // the counter holds the function that deletes the mode
    return true;
}
#pragma comment(linker, "/alternatename:?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z=@Add@16")
extern "C" void __fastcall Remove(void* self, int, unsigned long mode) { CHECK(self == g_manager); Log("remove%d", mode); }
#pragma comment(linker, "/alternatename:?RemoveMode@CTCCreatureModeManager@@QAEXK@Z=@Remove@12")
static void Set(float x, float y, float z)
{
    int i; static const long types[7] = { 0x30, 0x31, 0x32, 0x80, 0x81, 0x82, 0x90 }; Clear(); for (i = 0; i < 7; ++i) { g_map2[i][0] = types[i]; g_map2[i][1] = (long)(i == 1 ? g_manager : i == 4 ? g_attacks : (char*)g_table); }
    At<void*>(g_thing, 0x44) = g_map2; At<void*>(g_thing, 0x48) = At<void*>(g_thing, 0x4C) = g_map2 + 7; At<unsigned long>(g_thing, 0x24) = 0x20000; At<unsigned long>(g_thing, 0x30) = ~2ul; At<void*>(g_thing, 0x60) = g_physics; At<void*>(g_physics, 0) = g_table; At<void*>(g_explosion, 0) = g_table;
    g_table[0x118 / 4] = (void*)Facing; g_table[0xFC / 4] = (void*)Angle; g_table[0x80 / 4] = (void*)ResetSet; g_table[1] = (void*)Type; g_type = 5; At<void*>(g_self, 0xC) = g_thing; At<void*>(g_self, 0x74) = g_entry; At<void*>(g_self, 0x118) = g_explosion;
    At<float>(g_self, 0x128) = x; At<float>(g_self, 0x12C) = y; At<float>(g_self, 0x130) = z; g_facing[0] = 0; g_facing[1] = -2; g_facing[2] = 9; g_difference = 0.3f; Cheat = 0;
    for (i = 0; i < 4; ++i) { g_components[i][0] = 9 + i; g_components[i][1] = (long)g_table; g_components[4 + i][0] = 9 + i; g_components[4 + i][1] = (long)g_table; } g_components[2][1] = (long)g_filter; g_components[6][1] = (long)g_default; At<long>(g_filter, 8) = 77; At<long>(g_default, 8) = 88;
    At<void*>(g_entry, 0xC) = g_list; At<void*>(g_list, 8) = g_components; At<void*>(g_list, 0xC) = At<void*>(g_list, 0x10) = g_components + 4; Defaults[0] = g_components[4]; Defaults[1] = Defaults[2] = g_components[8]; g_text = g_name; std::memset(g_reset, 0, sizeof g_reset);
}
static bool Same(const float* p, float x, float y, float z) { bool same = std::fabs(p[0] - x) < 1e-5 && std::fabs(p[1] - y) < 1e-5 && std::fabs(p[2] - z) < 1e-5; if (!same) std::printf("(%g %g %g)\n", p[0], p[1], p[2]); return same; }
static void Run(const char* expected, float x, float y, float nx, float ny, float angle)       // the hit direction, the new facing and the angle of the explosion afterwards
{
    g_blocks = 0; Row(g_self); EXPECT(expected); CHECK(Same(&At<float>(g_self, 0x128), x, y, 0)); if (g_type != 0x1D) CHECK(Same(g_reset, 0, 0, 1) && Same(g_reset + 3, nx, ny, 0)); CHECK(std::fabs(g_angle - angle) < 1e-5); CHECK(g_blocks == 2 && g_strings == 1); g_strings = 0;      // the mode keeps one string
}
#define END "base turn text77 mode add remove13 "
#define BACK "RESPONSE_GENERIC_HIT_BACK_KNOCKDOWN "
#define LEFT "RESPONSE_GENERIC_HIT_LEFT_KNOCKDOWN "
#define RIGHT "RESPONSE_GENERIC_HIT_RIGHT_KNOCKDOWN "
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeBase@CTCCreatureModeManager@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_Never")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeExplosiveForcePushed@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnActivate@CModeExplosiveForcePushed@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeExplosiveForcePushed@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeExplosiveForcePushed@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeExplosiveForcePushed@NCreatureMode@@UAEXAAVCAnimateThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetType@CModeExplosiveForcePushed@NCreatureMode@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:??1CModeBase@CTCCreatureModeManager@@UAE@XZ=_Never")
int main()
{
    Set(3, 4, 12); Run("reorient unit " BACK END, 0.6f, 0.8f, 0.6f, 0.8f, 0.602416f); CHECK(At<char>(g_self, 0x134) == 0);
    Set(3, 4, 12); g_difference = -0.3f; At<char>(g_thing, 0x10) = 1; Run("reorient unit " BACK END, 0.6f, 0.8f, 0.6f, 0.8f, 0.602416f); CHECK(At<char>(g_self, 0x134) == 1);
    Set(-3, 4, 0); g_difference = 0.25f; At<char>(g_thing, 0x10) = 1; Run("reorient unit " RIGHT END, -0.6f, 0.8f, 0.6f, -0.8f, 0.397584f); CHECK(At<char>(g_self, 0x134) == 0);
    Set(3, -4, 0); g_difference = 0; Run("reorient unit " RIGHT END, 0.6f, -0.8f, -0.6f, 0.8f, 0.897584f); Set(-5, 0, 0); g_difference = -0.25f; Run("reorient unit " LEFT END, -1, 0, 1, 0, 0.25f);
    Set(0, 0, 7); Run("reorient facing unit " BACK END, 0, -1, 0, -1, 0); Set(0.0005f, 0, 0); Run("reorient facing unit " BACK END, 0, -1, 0, -1, 0); Set(0, 0, 0); g_facing[1] = 0.0005f; Run("reorient facing " BACK END, 1, 0, 1, 0, 0.75f);
    Set(0.0f, 0.002f, 0); Run("reorient unit " BACK END, 0, 1, 0, 1, 0.5f); Set(0.002f, 0, 0); g_difference = -0.01f; Run("reorient unit " LEFT END, 1, 0, -1, 0, 0.75f);
    Set(1, 0, 0); At<unsigned long>(g_thing, 0x30) = 2; Run("reorient cancel player-34 unit " BACK END, 1, 0, 1, 0, 0.75f); Set(1, 0, 0); At<unsigned long>(g_thing, 0x30) = 2; Cheat = 1; Run("reorient cancel reset player-34 unit " BACK END, 1, 0, 1, 0, 0.75f);
    Set(1, 0, 0); g_type = 0x1D; Run("reorient unit " BACK "base text77 mode add remove13 ", 1, 0, 1, 0, 0.75f);
    Set(1, 0, 0); At<void*>(g_entry, 0xC) = 0; Run("reorient unit " BACK "base turn text88 mode add remove13 ", 1, 0, 1, 0, 0.75f); Set(1, 0, 0); g_components[2][0] = 12; Run("reorient unit " BACK "base turn text88 mode add remove13 ", 1, 0, 1, 0, 0.75f);
    Set(1, 0, 0); At<long>(g_filter, 8) = 3; g_text = 0; Run("reorient unit " BACK "base turn text3 mode add remove13 ", 1, 0, 1, 0, 0.75f);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00867200_TEST PASS\n");
    return 0;
}
