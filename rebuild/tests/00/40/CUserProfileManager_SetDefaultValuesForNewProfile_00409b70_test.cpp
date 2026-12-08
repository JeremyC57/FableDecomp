// Behaviour test for CUserProfileManager::SetDefaultValuesForNewProfile @ 0x00409B70: the NewProfile copies get their defaults;
// the video options come from the config-detection globals, else the CONFIG_OPTIONS_DEFAULTS_DEF values clamped by the caps;
// antialiasing is the def's (0 with no def) clamped by the cap; the resolution is the display mode matching the config / def /
// render-target size and depth; the refresh rate is the nearest option not above the display rate, walked down to the cap.
// The body is the row's, over stand-ins for the def pointer, the display manager and the clamp helpers.
#include <stdio.h>
#include <stdlib.h>
#include <vector>

class CConfigOptionsDefaultsDef { public:
    unsigned long Antialiasing; long ResolutionWidth, ResolutionHeight, BitDepth;
    float TextureDetail, MaxTextureDetail, ShadowDetail, MaxShadowDetail, MeshDetail, MaxMeshDetail, EffectsDetail, MaxEffectsDetail;
};
template<class T> class CDefPointer { public:
    T* P; CDefPointer(T* p = 0) : P(p) {}
    bool IsNull() const { return P == 0; }
    T* operator->() const { return P; }
};
class C2DExtentsI { public: long X, Y; C2DExtentsI(long x, long y) : X(x), Y(y) {} };
class CDisplayModeDesc { public: C2DExtentsI Dimensions; long BitsPerPixel; };
class CDisplayManager { public:
    long BitDepth, Refresh; C2DExtentsI Target;
    long GetBitDepth() const { return BitDepth; }
    long GetRefreshRate() const { return Refresh; }
    const C2DExtentsI GetRenderTargetDimensions() { return Target; }
};
static CDisplayManager g_display = { 16, 72, C2DExtentsI(1024, 768) };
class CSystemManager { public: CDisplayManager* GetDisplayManager() { return &g_display; } };
static CSystemManager g_system;
static CSystemManager* GFGetSystemManager() { return &g_system; }

static long g_MaxDetailA = -1, g_MaxDetailB = -1, g_MaxDetailC = -1, g_MaxDetailD = -1;
static long g_DetailA = -1, g_DetailB = -1, g_DetailC = -1, g_DetailD = -1;
static long g_MaxAntialiasing = -1, g_MaxResolutionWidth = -1, g_MaxRefreshRate = -1, g_MemoryA = 0, g_MemoryB = 0;
static const long g_refreshRateOptions[4] = { 0, 60, 75, 85 };
static CConfigOptionsDefaultsDef* g_def;

class CUserProfileManager { public:
    bool SubtitlingEnabledNewProfile, VibrationEnabledNewProfile, CameraXYInvertedNewProfile, CameraYZInvertedNewProfile,
         CameraFPBowXYInvertedNewProfile, CameraFPBowYZInvertedNewProfile, CameraPCBowXYInvertedNewProfile,
         CameraPCBowYZInvertedNewProfile, CameraPCViewHeroXYInvertedNewProfile, CameraPCViewHeroYZInvertedNewProfile,
         TutorialSystemEnabledNewProfile, GuildMasterEnabledNewProfile, HUDTooltipEnabledNewProfile;
    float GammaNewProfile, HUDAlphaNewProfile, SoundVolumeNewProfile, MusicVolumeNewProfile, DialogueVolumeNewProfile;
    bool UsingHeadPhonesNewProfile, ShowingBuddyNamesNewProfile;
    unsigned long AntialiasingNewProfile;
    float TextureDetailNewProfile, ShadowDetailNewProfile, MeshDetailNewProfile;
    unsigned long ResolutionNewProfile, RefreshRateNewProfile;
    bool VerticalSyncEnabledNewProfile;
    long ScoreBoardProxyPort, ScoreBoardServerPort;
    float EffectsDetailNewProfile;
    unsigned long ScreenAspectRatioNewProfile;
    bool CameraResettingNewProfile;
    float CameraSensitivityNewProfile;
    bool ShowTargetingStatusNewProfile, NewProfileToUseWASD;
    std::vector<CDisplayModeDesc> DisplayModes;

    CDefPointer<const CConfigOptionsDefaultsDef> GetConfigOptionsDefaultsDef() const { return CDefPointer<const CConfigOptionsDefaultsDef>(g_def); }
    const std::vector<CDisplayModeDesc>& GetDisplayModes() const { return DisplayModes; }
    // ClampVideoOption 0x004068D0 / ClampAntialiasing 0x00409140 / ClampResolution / ClampRefreshRate (landed bodies' rules).
    void ClampVideoOption(float& out, float config, float def, float configMax, float defMax) {
        if (config != -1.0f) { out = config; return; }
        out = def != -1.0f ? def : 0.0f;
        if (configMax != -1.0f) { if (out > configMax) out = configMax; }
        else if (defMax != -1.0f) { if (out > defMax) out = defMax; }
        else if (def == -1.0f) out = 0.0f;
    }
    void ClampAntialiasing(unsigned long& aa, long cap) { if (cap != -1 && (long)aa > cap) aa = cap; }
    void ClampResolution(unsigned long& resolution, long maxWidth) {
        if (resolution >= DisplayModes.size()) resolution = 0;
        if (maxWidth != -1) while (resolution > 0 && DisplayModes[resolution].Dimensions.X > maxWidth) --resolution;
    }
    void ClampRefreshRate(unsigned long& rate, long cap) {
        if (rate >= 4) rate = 0;
        if (cap != -1) while (rate > 0 && g_refreshRateOptions[rate] > cap) --rate;
    }
    void SetDefaultValuesForNewProfile();
};

void CUserProfileManager::SetDefaultValuesForNewProfile()
{
    SubtitlingEnabledNewProfile = true;
    VibrationEnabledNewProfile = true;
    CameraXYInvertedNewProfile = false;
    CameraYZInvertedNewProfile = false;
    CameraFPBowXYInvertedNewProfile = false;
    CameraFPBowYZInvertedNewProfile = false;
    CameraPCBowXYInvertedNewProfile = false;
    CameraPCBowYZInvertedNewProfile = false;
    CameraPCViewHeroXYInvertedNewProfile = false;
    CameraPCViewHeroYZInvertedNewProfile = false;
    TutorialSystemEnabledNewProfile = true;
    GuildMasterEnabledNewProfile = true;
    HUDTooltipEnabledNewProfile = true;
    GammaNewProfile = 1.0f;
    HUDAlphaNewProfile = 1.0f;
    SoundVolumeNewProfile = 0.8f;
    MusicVolumeNewProfile = 0.6f;
    DialogueVolumeNewProfile = 0.9f;
    ShowingBuddyNamesNewProfile = false;
    UsingHeadPhonesNewProfile = false;
    CameraSensitivityNewProfile = 0.5f;
    CameraResettingNewProfile = true;

    CDefPointer<const CConfigOptionsDefaultsDef> pdefaults = GetConfigOptionsDefaultsDef();
    if (pdefaults.IsNull()) {
        ClampVideoOption(EffectsDetailNewProfile, (float)g_DetailA, -1.0f, (float)g_MaxDetailA, -1.0f);
        ClampVideoOption(TextureDetailNewProfile, (float)g_DetailD, -1.0f, (float)g_MaxDetailD, -1.0f);
        ClampVideoOption(MeshDetailNewProfile, (float)g_DetailC, -1.0f, (float)g_MaxDetailC, -1.0f);
        ClampVideoOption(ShadowDetailNewProfile, (float)g_DetailB, -1.0f, (float)g_MaxDetailB, -1.0f);
    } else {
        ClampVideoOption(EffectsDetailNewProfile, (float)g_DetailA, pdefaults->EffectsDetail, (float)g_MaxDetailA, pdefaults->MaxEffectsDetail);
        ClampVideoOption(TextureDetailNewProfile, (float)g_DetailD, pdefaults->TextureDetail, (float)g_MaxDetailD, pdefaults->MaxTextureDetail);
        ClampVideoOption(MeshDetailNewProfile, (float)g_DetailC, pdefaults->MeshDetail, (float)g_MaxDetailC, pdefaults->MaxMeshDetail);
        ClampVideoOption(ShadowDetailNewProfile, (float)g_DetailB, pdefaults->ShadowDetail, (float)g_MaxDetailB, pdefaults->MaxShadowDetail);
    }
    if (!pdefaults.IsNull())
        AntialiasingNewProfile = pdefaults->Antialiasing;
    else
        AntialiasingNewProfile = 0;
    ClampAntialiasing(AntialiasingNewProfile, g_MaxAntialiasing);

    C2DExtentsI resolution(-1, -1);
    long bit_depth = GFGetSystemManager()->GetDisplayManager()->GetBitDepth();
    if ((long)g_MemoryA > 0)
        resolution.X = g_MemoryA;
    if ((long)g_MemoryB > 0)
        resolution.Y = g_MemoryB;
    if (!pdefaults.IsNull()) {
        if (resolution.X == -1)
            resolution.X = pdefaults->ResolutionWidth;
        if (resolution.Y == -1)
            resolution.Y = pdefaults->ResolutionHeight;
        bit_depth = pdefaults->BitDepth;
    }
    if (resolution.X == -1)
        resolution.X = GFGetSystemManager()->GetDisplayManager()->GetRenderTargetDimensions().X;
    if (resolution.Y == -1)
        resolution.Y = GFGetSystemManager()->GetDisplayManager()->GetRenderTargetDimensions().Y;
    const std::vector<CDisplayModeDesc>& modes = GetDisplayModes();
    ResolutionNewProfile = 0;
    for (std::vector<CDisplayModeDesc>::const_iterator it = modes.begin(); it != modes.end(); ++it) {
        if (it->Dimensions.X == resolution.X && it->Dimensions.Y == resolution.Y && it->BitsPerPixel == bit_depth)
            break;
        ++ResolutionNewProfile;
    }
    ClampResolution(ResolutionNewProfile, g_MaxResolutionWidth);

    long refresh_rate = GFGetSystemManager()->GetDisplayManager()->GetRefreshRate();
    RefreshRateNewProfile = 0;
    for (unsigned long count = 1; count < 4; ++count) {
        if (abs(refresh_rate - g_refreshRateOptions[count]) < abs(refresh_rate - g_refreshRateOptions[RefreshRateNewProfile]) && g_refreshRateOptions[count] <= refresh_rate)
            RefreshRateNewProfile = count;
    }
    ClampRefreshRate(RefreshRateNewProfile, g_MaxRefreshRate);

    ScreenAspectRatioNewProfile = 0;
    VerticalSyncEnabledNewProfile = true;
    ScoreBoardServerPort = 80;
    ScoreBoardProxyPort = 0;
    NewProfileToUseWASD = true;
    ShowTargetingStatusNewProfile = true;
}

static void Mode(CUserProfileManager& m, long x, long y, long bits)
{
    CDisplayModeDesc d = { C2DExtentsI(x, y), bits };
    m.DisplayModes.push_back(d);
}

int main()
{
    int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d\n", __LINE__); ++fails; } } while (0)
    CUserProfileManager m;
    Mode(m, 800, 600, 16); Mode(m, 1024, 768, 16); Mode(m, 1024, 768, 32); Mode(m, 1280, 1024, 32);

    // No def: render-target 1024x768 at the display depth 16; display 72 Hz -> 60 (75 is above it).
    g_def = 0;
    m.SetDefaultValuesForNewProfile();
    CHECK(m.SubtitlingEnabledNewProfile && m.VibrationEnabledNewProfile && !m.CameraXYInvertedNewProfile && m.HUDTooltipEnabledNewProfile);
    CHECK(m.GammaNewProfile == 1.0f && m.SoundVolumeNewProfile == 0.8f && m.MusicVolumeNewProfile == 0.6f && m.DialogueVolumeNewProfile == 0.9f);
    CHECK(m.CameraSensitivityNewProfile == 0.5f && m.CameraResettingNewProfile && !m.ShowingBuddyNamesNewProfile && !m.UsingHeadPhonesNewProfile);
    CHECK(m.AntialiasingNewProfile == 0 && m.EffectsDetailNewProfile == 0.0f && m.TextureDetailNewProfile == 0.0f);
    CHECK(m.ResolutionNewProfile == 1);
    CHECK(m.RefreshRateNewProfile == 1);
    CHECK(m.ScreenAspectRatioNewProfile == 0 && m.VerticalSyncEnabledNewProfile && m.ScoreBoardServerPort == 80 && m.ScoreBoardProxyPort == 0);
    CHECK(m.NewProfileToUseWASD && m.ShowTargetingStatusNewProfile);

    // A def: its 1280x1024x32 and antialiasing 4 (capped at 2); detail from the def clamped by its maximum unless a config
    // value is set; display 85 Hz capped to 75.
    CConfigOptionsDefaultsDef def = { 4, 1280, 1024, 32, 2.0f, 1.0f, 0.5f, 1.0f, 0.25f, 1.0f, 3.0f, 2.0f };
    g_def = &def; g_MaxAntialiasing = 2; g_display.Refresh = 85; g_MaxRefreshRate = 75; g_DetailC = 1;
    m.SetDefaultValuesForNewProfile();
    CHECK(m.AntialiasingNewProfile == 2);
    CHECK(m.ResolutionNewProfile == 3);
    CHECK(m.RefreshRateNewProfile == 2);
    CHECK(m.TextureDetailNewProfile == 1.0f && m.ShadowDetailNewProfile == 0.5f && m.EffectsDetailNewProfile == 2.0f && m.MeshDetailNewProfile == 1.0f);

    // Config-detection size wins over the def's: 1024 x (def height 1024) has no mode -> index past the end -> clamped to 0.
    g_MemoryA = 1024;
    m.SetDefaultValuesForNewProfile();
    CHECK(m.ResolutionNewProfile == 0);

    if (fails == 0)
        printf("00409b70_TEST PASS\n");
    return fails;
}