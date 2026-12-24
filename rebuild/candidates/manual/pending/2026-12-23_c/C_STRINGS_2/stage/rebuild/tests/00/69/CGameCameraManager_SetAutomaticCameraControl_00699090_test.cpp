// Behaviour test for 0x00699090 CGameCameraManager::SetAutomaticCameraControl: UsingCameraManually (+0x12C) clear -> the sound
// "CAMERA_LIST_PUSH_ERROR" and return; set -> the sound "SET_AUTO_CONTROL", PushCurrentManualMode, then both flags clear.
// The callee PlayCameraSoundThroughObservedThing is in an unnamed namespace, so no other object can define it: the test includes the
// row's source, with the method under a test name, and defines the callees here.
#define SetAutomaticCameraControl SetAutomaticCameraControl_UnderTest
#include "../src/compiled/00/69/CGameCameraManager_SetAutomaticCameraControl_00699090.cpp"
#include <cstdio>
#include <cstring>
static int g_ctor = 0, g_dtor = 0, g_get = 0, g_sound = 0, g_push = 0; static long g_n = 0; static const char* g_s = 0; static const void* g_name = 0;
static int g_order = 0, g_soundAt = 0, g_pushAt = 0;
static long g_thing[4], g_def[4]; static const void* g_pointer = 0;
CCharString::CCharString(const char* s, long n) { g_s = s; g_n = n; ++g_ctor; g_name = this; }
CCharString::~CCharString() { ++g_dtor; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++g_get; g_pointer = this; return (CBaseObject*)g_thing; }
void CGameCameraManager::PushCurrentManualMode() { ++g_push; g_pushAt = ++g_order; }
namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound)
{
    ++g_sound; g_soundAt = ++g_order;
    if (thing == 0 || (const void*)&def != (const void*)g_def || (const void*)&sound != g_name || g_dtor != g_ctor - 1) g_sound += 100;
} }
int main()
{
    static long raw[0x400]; char* m = (char*)raw; CGameCameraManager& manager = *(CGameCameraManager*)raw;
    if (sizeof(CGameCameraManager) > sizeof(raw)) { std::printf("FAIL size\n"); return 1; }
    std::memset(raw, 0, sizeof(raw)); *(const void**)(m + 0x134) = g_def;
    manager.SetAutomaticCameraControl();
    if (!(g_ctor == 1 && g_dtor == 1 && g_get == 1 && g_sound == 1 && g_push == 0 && m[0x12c] == 0 && g_n == -1 && g_pointer == m + 0x100
          && g_s && std::strcmp(g_s, "CAMERA_LIST_PUSH_ERROR") == 0)) { std::printf("FAIL automatic\n"); return 1; }
    m[0x12c] = 1; m[0x12d] = 7;
    manager.SetAutomaticCameraControl();
    if (!(g_ctor == 2 && g_dtor == 2 && g_get == 2 && g_sound == 2 && g_push == 1 && g_pushAt > g_soundAt && m[0x12c] == 0 && m[0x12d] == 0 && g_n == -1
          && g_s && std::strcmp(g_s, "SET_AUTO_CONTROL") == 0)) { std::printf("FAIL manual\n"); return 1; }
    std::printf("CGameCameraManager_00699090_TEST PASS\n");
    return 0;
}
