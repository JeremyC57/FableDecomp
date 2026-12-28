// Behaviour test for 0x0049E080, CWorld::RenderUpdate. It links the row's object.
// The thing manager becomes the current one and is updated, the environment gets the interpolation. With a sound manager the sound camera is asked for; its receiver gets place, forward and up only when both axes are longer than the limit; the sound manager is updated in every case.
#include <cstdio>
#include <cstring>

class C3DVector { public: float X, Y, Z; C3DVector() { } C3DVector(const C3DVector& o) : X(o.X), Y(o.Y), Z(o.Z) { } };
class CInterpolationInfo { public: float Values[4]; };
class CCamera { public: C3DVector WorldPosition, Up, Forward; long Rest[5]; };
class CThingManager { public: void RenderUpdateThings(const CInterpolationInfo* info); };
class CEnvironment { public: void RenderUpdate(float interpolate); };
class CThing { public: static void __fastcall SetCurrentThingManager(CThingManager& manager); };
class CWorld { public: CCamera GetCurrentSoundCamera(const CInterpolationInfo& info) const; void RenderUpdate(const CInterpolationInfo* info); };
class CASoundManager;
CASoundManager* PSoundManager;
extern const float DELTA_NOTIONAL_ZERO; const float DELTA_NOTIONAL_ZERO = 0.5f;
static char g_log[16]; static int g_n; static bool g_ok; static void* g_world[32]; static long g_things, g_environment; static CInterpolationInfo g_info; static CCamera g_camera; static void **g_sound[1], **g_receiver[1];
static void Note(char what, bool right) { g_log[g_n++] = what; g_ok = g_ok && right; }
void __fastcall CThing::SetCurrentThingManager(CThingManager& manager) { Note('S', (void*)&manager == &g_things); }
void CThingManager::RenderUpdateThings(const CInterpolationInfo* info) { Note('T', (void*)this == &g_things && info == &g_info); }
void CEnvironment::RenderUpdate(float interpolate) { Note('E', (void*)this == &g_environment && interpolate == 0.25f); }
CCamera CWorld::GetCurrentSoundCamera(const CInterpolationInfo& info) const { Note('G', (void*)this == g_world && &info == &g_info); return g_camera; }
static bool Same(const C3DVector& a, const C3DVector& b) { return std::memcmp(&a, &b, 12) == 0; }
static void* __fastcall GetReceiver(void* self) { Note('R', self == g_sound); return g_receiver; }
static void __fastcall Update(void* self) { Note('U', self == g_sound); }
static void __fastcall SetPosition(void* self, int, const C3DVector& p) { Note('P', self == g_receiver && Same(p, g_camera.WorldPosition)); }
static void __fastcall SetOrientation(void* self, int, const C3DVector& forward, const C3DVector& up) { Note('O', self == g_receiver && Same(forward, g_camera.Forward) && Same(up, g_camera.Up)); }
#define CHECK(x) if (!(x)) { std::printf("0049e080_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    if (sizeof(CCamera) != 0x38) return 3;
    static void *sound[12], *receiver[4]; sound[3] = (void*)Update; sound[11] = (void*)GetReceiver; receiver[1] = (void*)SetPosition; receiver[3] = (void*)SetOrientation; g_sound[0] = sound; g_receiver[0] = receiver;
    g_world[20] = &g_things; g_world[6] = &g_environment; g_info.Values[0] = 9.0f; g_info.Values[1] = 0.25f; g_info.Values[2] = 8.0f;
    static const float axis[8][3] = { { 0, 0, 0 }, { 0.5f, 0, 0 }, { 0, 0.4f, 0 }, { 0.6f, 0, 0 }, { 0, -0.6f, 0 }, { 0, 0, 0.6f }, { 0.4f, 0, 0.4f }, { 3, 2, 1 } };   // the limit is 0.5
    static const bool longer[8] = { false, false, false, true, true, true, true, true };
    for (int s = 0; s < 2; ++s) for (int f = 0; f < 8; ++f) for (int u = 0; u < 8; ++u) {
        std::memset(g_log, 0, sizeof g_log); g_n = 0; g_ok = true; PSoundManager = s ? (CASoundManager*)g_sound : 0;
        g_camera.WorldPosition.X = 1.0f + f; g_camera.WorldPosition.Y = 2.0f + u; g_camera.WorldPosition.Z = 3.0f; std::memcpy(&g_camera.Forward, axis[f], 12); std::memcpy(&g_camera.Up, axis[u], 12);
        ((CWorld*)g_world)->RenderUpdate(&g_info);
        CHECK(g_ok && std::strcmp(g_log, !s ? "STE" : longer[f] && longer[u] ? "STEGRPOU" : "STEGU") == 0)
    }
    std::printf("0049e080_TEST PASS\n");
    return 0;
}
