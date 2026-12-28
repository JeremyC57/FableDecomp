// Behaviour test for 0x00417001, CMainGameComponent::Render. It links the row's object.
// Every combination of the states: application active, render allowed, frame 1 or 2, forced frames, paused, bullet time, client free, the override flag, and a time before, inside and after the turn.
// Compared: the order of the calls, all 13 words of the interpolation info that the world and the display get and that is kept, the counters, the times, and that no other byte of the component changes.
#include <cstdio>
#include <cstring>

#define CHECK(x) if (!(x)) { std::printf("00417001_TEST FAIL line %d\n", __LINE__); return 1; }
int main();
class CInterpolationInfo { public: float V[12]; long Time; CInterpolationInfo(); };   // six pairs (time, interpolation): current, last, paused current, paused last, bullet current, bullet last
class CThingManager { long x; };
class CWorld { public: void RenderUpdate(const CInterpolationInfo* info); static long __fastcall GetFrame(); };
class CThing { public: static void __fastcall SetCurrentThingManager(CThingManager& manager); };
class CSystemManager { public: bool IsApplicationActive(); };
CSystemManager* __fastcall GFGetSystemManager();
class CBulletTimeManager { public: bool IsBulletTimeActive() const; float ConvertInterpolateToBulletTimeInterpolate(float interpolate) const; };
class CDisplayEngine { public: void Render(const CInterpolationInfo* info, bool turn, bool b); };
struct CNetworkClient { bool IsFreeToRender() const; };
template <class T> const T& __fastcall GFLimitReturn(const T& value, const T& lower, const T& upper);
long GForceRenderFramesPerSec; bool g_b13B8688; unsigned long GRenderFrame;
class CMainGameComponent { friend int main(); protected: static long ConstantFPS;
    double GetCurrentGameTime() const; double GetPredictedTimeSinceLastRenderFrame() const; double GetGameTimeOfNextPresentCompletion() const; void ForceRender(long frames); virtual void Render(); };
long CMainGameComponent::ConstantFPS;

static long g_game[0x161e8 / 4], g_world[64], g_display[32], g_system, g_bullet; static CThingManager g_things;
static char g_log[32]; static int g_n; static bool g_ok, g_active, g_isBullet, g_free; static long g_frame, g_forced; static double g_present, g_now; static CInterpolationInfo *g_shown, *g_drawn;
static void Note(char what, bool right) { g_log[g_n++] = what; g_ok = g_ok && right; }
CInterpolationInfo::CInterpolationInfo() { for (int i = 0; i < 12; ++i) V[i] = 100.0f + i; Time = -1; Note('i', true); }
static CThingManager* __fastcall GetThingManager(void* self) { Note('m', self == g_world); return &g_things; }
void __fastcall CThing::SetCurrentThingManager(CThingManager& manager) { Note('s', &manager == &g_things); }
CSystemManager* __fastcall GFGetSystemManager() { return (CSystemManager*)&g_system; }
bool CSystemManager::IsApplicationActive() { Note('a', (void*)this == &g_system); return g_active; }
long __fastcall CWorld::GetFrame() { return g_frame; }
void CWorld::RenderUpdate(const CInterpolationInfo* info) { Note('w', (void*)this == g_world); *g_shown = *info; }
bool CBulletTimeManager::IsBulletTimeActive() const { Note('b', (void*)this == &g_bullet); return g_isBullet; }
float CBulletTimeManager::ConvertInterpolateToBulletTimeInterpolate(float interpolate) const { Note('c', (void*)this == &g_bullet); return interpolate * 2.0f + 30.0f; }
void CDisplayEngine::Render(const CInterpolationInfo* info, bool turn, bool b) { Note('d', (void*)this == g_display && turn && b); *g_drawn = *info; g_now += 4.0; }
bool CNetworkClient::IsFreeToRender() const { g_ok = g_ok && (char*)this == (char*)g_game + 0x13ab8; return g_free; }
template <> const double& __fastcall GFLimitReturn<double>(const double& value, const double& lower, const double& upper) { Note('l', lower == 0.0 && upper == 1.0); return value < lower ? lower : value > upper ? upper : value; }
double CMainGameComponent::GetCurrentGameTime() const { g_ok = g_ok && (void*)this == g_game; return g_now += 0.5; }
double CMainGameComponent::GetPredictedTimeSinceLastRenderFrame() const { g_ok = g_ok && (void*)this == g_game; return 0.125; }
double CMainGameComponent::GetGameTimeOfNextPresentCompletion() const { g_ok = g_ok && (void*)this == g_game; return g_present; }
void CMainGameComponent::ForceRender(long frames) { Note('f', (void*)this == g_game); g_forced = frames; }
static long& Word(long* at, int offset) { return *(long*)((char*)at + offset); }
static char& Byte(long* at, int offset) { return *((char*)at + offset); }
int main()
{
    static long want[0x161e8 / 4]; static void* table[4]; table[3] = (void*)GetThingManager; g_world[0] = (long)table; g_world[0x68 / 4] = (long)&g_bullet; g_display[0x68 / 4] = 77;
    static CInterpolationInfo shown, drawn; g_shown = &shown; g_drawn = &drawn; CMainGameComponent::ConstantFPS = 4;
    for (int c = 0; c < 256; ++c) for (int k = 0; k < 9; ++k) {
        g_active = (c & 1) != 0; bool allow = (c & 2) != 0, paused = (c & 8) != 0; g_frame = c & 4 ? 2 : 1; g_isBullet = (c & 16) != 0; g_free = (c & 32) != 0; g_b13B8688 = (c & 64) != 0;
        GForceRenderFramesPerSec = c & 128 ? k % 3 + 3 : 0; g_present = 2.0 + (k / 3) * 0.5 + k % 3 * 0.0625;        // 8 .. 12.5 turns; the turn is 10
        for (int i = 0; i < 0x161e8 / 4; ++i) g_game[i] = 0x01010101 * (i % 7 + 1);
        Word(g_game, 0x24) = (long)g_world; Word(g_game, 0x28) = (long)g_display; Word(g_game, 0x48) = 10; for (int j = 0; j < 12; ++j) ((float*)((char*)g_game + 0x70))[j] = 200.0f + j;
        Byte(g_game, 0x161b8) = 1; Byte(g_game, 0x161e1) = allow; Byte(g_game, 0x161e2) = 0; Byte(g_world, 0xa4) = paused; GRenderFrame = 0;
        std::memcpy(want, g_game, sizeof want); std::memset(g_log, 0, sizeof g_log); g_n = 0; g_ok = true; g_forced = 0; g_now = 50.0;
        char log[32]; std::strcpy(log, "imsa"); CInterpolationInfo info; g_n = 0; std::memset(g_log, 0, sizeof g_log);
        if (g_active && allow && g_frame > 1) {
            if (GForceRenderFramesPerSec > 0) { std::strcat(log, "f"); Byte(want, 0x161e2) = 1; }
            else {
                const float* old = (const float*)((const char*)g_game + 0x70); double at = g_present * 4 - 10; float turn = (float)(at < 0 ? 0 : at > 1 ? 1 : at);
                info.V[6] = old[4]; info.V[7] = old[5]; info.Time = 10; std::strcat(log, "l");
                if (!paused) { info.V[2] = old[0]; info.V[3] = old[1]; info.V[0] = info.V[4] = info.V[8] = 0.125f; info.V[1] = info.V[5] = info.V[9] = turn; std::strcat(log, "b"); if (g_isBullet) { info.V[9] = turn * 2 + 30; info.V[11] = old[1] * 2 + 30; std::strcat(log, "cc"); } }
                else { info.V[2] = old[2]; info.V[3] = old[3]; info.V[0] = old[0]; info.V[1] = old[1]; info.V[8] = old[8]; info.V[9] = old[9]; info.V[4] = 0.125f; info.V[5] = turn; }
                std::memcpy((char*)want + 0x70, &info, 0x34); std::strcat(log, "w");
                if (!g_free) ++Word(want, 0x161e4);
                if (g_free || g_b13B8688) { std::strcat(log, "d"); Word(want, 0x161e4) = 0; ++Word(want, 0x16138); Byte(want, 0x161e2) = 1; double t = 51.0; std::memcpy((char*)want + 0x161a8, &t, 8); t = 5.0; std::memcpy((char*)want + 0x68, &t, 8); }
            }
        }
        g_n = 0; std::memset(g_log, 0, sizeof g_log); long frames = GForceRenderFramesPerSec;
        ((CMainGameComponent*)g_game)->CMainGameComponent::Render();
        CHECK(g_ok && std::strcmp(g_log, log) == 0 && GRenderFrame == 77 && std::memcmp(g_game, want, sizeof want) == 0)
        if (std::strchr(log, 'f')) CHECK(g_forced == (frames < 4 ? 4 : frames) && GForceRenderFramesPerSec == g_forced)
        if (!std::strchr(log, 'f')) CHECK(GForceRenderFramesPerSec == frames)
        if (std::strchr(log, 'w')) CHECK(std::memcmp(&shown, &info, sizeof info) == 0)
        if (std::strchr(log, 'd')) CHECK(std::memcmp(&drawn, &info, sizeof info) == 0)
    }
    std::printf("00417001_TEST PASS\n");
    return 0;
}
