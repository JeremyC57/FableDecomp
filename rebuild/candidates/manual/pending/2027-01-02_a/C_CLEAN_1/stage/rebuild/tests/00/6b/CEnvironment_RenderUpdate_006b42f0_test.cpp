// Behaviour test of 0x006B42F0 CEnvironment::RenderUpdate, run on the row's own object. The functions that it calls are written here: each
// notes its call with its arguments, so the order of the calls is compared too. All numbers are exact in a float, and so are the results.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_RENDERUPDATE
#define FABLE_RETAIL_CENVIRONMENT_TICKSTATES
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERFACE
#define FABLE_RETAIL_CENVIRONMENT_VIRTUALS
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RENDERFRAME
#define FABLE_RETAIL_C3DVECTOR_ACCURATENORMALISE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/CEnvironment.h"
#include "engine/CEnvironmentSpellEffectInterface.h"
#include "engine/CEngineColourFilterSettings.h"
#include "engine/CMainGameComponent.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

typedef CIDrawEnvironmentParams::CThemeChannel Channel;
typedef NEnvironmentInternal::CBlendedEnvironmentTheme Theme;
static char g_log[8192]; static int g_fails;
static void Note(const char* f, ...) { va_list a; va_start(a, f); size_t n = strlen(g_log); if (n < sizeof g_log - 200) vsprintf(g_log + n, f, a); va_end(a); }
static void Check(bool ok, const char* what, long i) { if (!ok && ++g_fails < 20) printf("not so: %s %ld\n", what, i); }
#define CHECK(c, i) Check(c, #c, i)

static double g_environmentWords[sizeof(CEnvironment) / 8 + 1];
#define ENV (*(CEnvironment*)g_environmentWords)
#define OUT (ENV.InterpolatedEnvironmentParams)
static double g_channelWords[6][sizeof(Channel) / 8];
#define CHANNEL(i) (*(Channel*)g_channelWords[i])
static Theme* g_static; static const Channel* g_empty; static float g_fraction; static int g_blends;

// ---- the functions outside ----
void CEnvironment::Update(float time) { Note("Update(%g);", time); PassedFirstUpdate = true; GameTickState.Time = 24.0f; }
Channel::CThemeChannel() { Note("Channel;"); g_empty = this; }
Channel::~CThemeChannel() { Note(g_empty == this ? "~Channel;" : "~OTHER;"); }
template<> void std::vector<Channel>::resize(size_type n, const Channel& x)
{
    Note("resize(%u)%s;", n, (void*)this == (void*)&OUT.ThemeChannels && &x == g_empty ? "" : " OTHER");
    *(Channel**)this = &CHANNEL(0); ((Channel**)this)[1] = &CHANNEL(0) + n;
}
Theme::CBlendedEnvironmentTheme() { Note("Theme;"); g_static = this; }
Theme::~CBlendedEnvironmentTheme() { }
extern "C" int __cdecl atexit(void (__cdecl* f)()) { if (g_static) Note("atexit;"); return 0; }   // the C library registers its own functions before main
static long TextureWord(long channel, long set, long which) { return 1000 * (g_blends + 1) + channel * 10 + set * 2 + which; }
void Theme::Blend(Theme& result, const Theme& other, float t) const
{
    long channel = this - ENV.PrevGameTickState.BlendedTheme;
    Note("Blend(%ld,%g)%s;", channel, t, &other == ENV.GameTickState.BlendedTheme + channel && &result == g_static ? "" : " OTHER");
    for (long i = 0; i < 19; ++i) { float* c = (float*)&result.Colours[i]; for (long k = 0; k < 4; ++k) c[k] = channel * 256 + i * 4 + k + t; }
    for (long j = 0; j < 30; ++j) result.Scalers[j] = channel * 256 + j + 128 + t;
    for (long s = 0; s < 3; ++s) { *(long*)&result.TextureSets[s].Textures = TextureWord(channel, s, 0); *(long*)&result.TextureSets[s].Blends = TextureWord(channel, s, 1); }
    ++g_blends;
}
template<> std::vector<long>& std::vector<long>::operator=(const std::vector<long>& x) { *(long*)this = *(const long*)&x; Note("t"); return *this; }
template<> std::vector<float>& std::vector<float>::operator=(const std::vector<float>& x) { *(long*)this = *(const long*)&x; Note("b"); return *this; }
C3DVector& C3DVector::AccurateNormalise()
{
    Note("Normalise %s;", this == &OUT.SunVector ? "sun" : this == &OUT.MoonVector ? "moon" : this == &OUT.DiffuseVector ? "diffuse" : "OTHER");
    X *= 2.0f; Y *= 4.0f; Z *= 8.0f; return *this;
}
static CEnvironmentSpellEffectInterface* const g_spells = (CEnvironmentSpellEffectInterface*)0x1230;
template <class T> static T Numbers(float first) { T r; float* f = (float*)&r; for (long i = 0; i < sizeof r / 4; ++i) f[i] = first + i; return r; }
CIDrawEnvironmentRadialBlurParameters CEnvironmentSpellEffectInterface::GetRenderFrameInterpolatedRadialBlurParameters(float t)
{ Note("Blur(%g)%s;", t, this == g_spells ? "" : " OTHER"); return Numbers<CIDrawEnvironmentRadialBlurParameters>(300 + t); }
CIDrawEnvironmentDisplacementParameters CEnvironmentSpellEffectInterface::GetRenderFrameInterpolatedDisplacementParameters(float t)
{ Note("Displacement(%g)%s;", t, this == g_spells ? "" : " OTHER"); return Numbers<CIDrawEnvironmentDisplacementParameters>(400 + t); }
CIDrawEnvironmentScreenFilterParameters CEnvironmentSpellEffectInterface::GetRenderFrameInterpolatedScreenFilterParameters(float t)
{ Note("Filter(%g)%s;", t, this == g_spells ? "" : " OTHER"); return Numbers<CIDrawEnvironmentScreenFilterParameters>(500 + t); }

// the engine: the main game component holds the display engine at +0x28, that one the 3D engine at +0x2C, whose slot 61 takes the colour filter
static void* g_slots[80]; static void* g_engine[1] = { g_slots }; static void* g_display[12]; static void* g_main[11];
CMainGameComponent* CMainGameComponent::PMainGameComponent = (CMainGameComponent*)g_main;
static void __fastcall SetFilter(void* self, int, const CEngineColourFilterSettings& filter)
{
    Note("SetFilter%s;", self == (void*)g_engine ? "" : " OTHER");
    for (long i = 0; i < 8; ++i) CHECK(((const float*)&filter)[i] == 500 + g_fraction + i, i);
}
static void __fastcall OtherSlot(void*, int, const void*) { Note("OTHER SLOT;"); }

// ---- the input and the expected result ----
static void SetVector(C3DVector& v, float first) { v.X = first; v.Y = first + 1; v.Z = first + 2; }
static void SetState(CEnvironment::CEnvironmentGameTickState& s, float first)
{
    s.Time = first; s.WindSpeed = first + 16; s.ThemeWindSpeed = first + 32;
    SetVector(s.WindDirection, first + 64); SetVector(s.ThemeWindDirection, first + 96); SetVector(s.SunVector, first + 128);
    SetVector(s.MoonVector, first + 160); SetVector(s.DiffuseVector, first + 192); SetVector(s.ShadowVector, first + 224);
}
static bool Is(const C3DVector& v, float first, float now, float mx, float my, float mz)   // the interpolated vector, times what AccurateNormalise above does
{ return v.X == (first + now) * mx && v.Y == (first + now + 1) * my && v.Z == (first + now + 2) * mz; }
static void Run(float fraction, float used, bool first, bool update)
{
    static char expect[8192]; long c, i, k; static double before[sizeof g_environmentWords / 8];
    g_log[0] = 0; g_fraction = used; g_blends = 0; g_empty = 0;
    ENV.PassedFirstUpdate = !update; ENV.SpellEffectInterface_ptr = g_spells;
    SetState(ENV.PrevGameTickState, 8.0f); SetState(ENV.GameTickState, 24.0f); SetVector(OUT.ShadowVector, 77.0f);
    if (update) ENV.GameTickState.Time = 8.0f;                 // Update gives the new time, which the result must use
    for (c = 0; c < 6; ++c) memset(&CHANNEL(c), 0, sizeof(Channel));
    memcpy(before, g_environmentWords, sizeof before);
    ENV.RenderUpdate(fraction);

    expect[0] = 0; char* e = expect;
    if (update) e += sprintf(e, "Update(0);");
    e += sprintf(e, "Channel;resize(6);~Channel;"); if (first) e += sprintf(e, "Theme;atexit;");
    for (c = 0; c < 6; ++c) e += sprintf(e, "Blend(%ld,%g);tbtbtb", c, used);
    sprintf(e, "Normalise sun;Normalise moon;Normalise diffuse;Blur(%g);Displacement(%g);Filter(%g);SetFilter;", used, used, used);
    if (strcmp(g_log, expect)) { ++g_fails; printf("calls\n %s\nexpected\n %s\n", g_log, expect); }

    float now = 16 * used;
    CHECK(OUT.Time == 8 + now, 0); CHECK(OUT.WindSpeed == 24 + now, 0); CHECK(OUT.ThemeWindSpeed == 40 + now, 0);
    CHECK(Is(OUT.WindDirection, 72, now, 1, 1, 1), 0); CHECK(Is(OUT.ThemeWindDirection, 104, now, 1, 1, 1), 0);
    CHECK(Is(OUT.SunVector, 136, now, 2, 4, 8), 0); CHECK(Is(OUT.MoonVector, 168, now, 2, 4, 8), 0); CHECK(Is(OUT.DiffuseVector, 200, now, 2, 4, 8), 0);
    CHECK(Is(OUT.ShadowVector, 77, 0, 1, 1, 1), 0);            // is not interpolated
    for (c = 0; c < 6; ++c) {
        for (i = 0; i < 19; ++i) for (k = 0; k < 4; ++k) CHECK(((float*)&CHANNEL(c).Colours[i])[k] == c * 256 + i * 4 + k + used, c * 100 + i);
        for (i = 0; i < 30; ++i) CHECK(CHANNEL(c).Scalers[i] == c * 256 + i + 128 + used, c * 100 + i);
        for (i = 0; i < 3; ++i) { g_blends = c; CHECK(*(long*)&CHANNEL(c).TextureSets[i].Textures == TextureWord(c, i, 0), c * 100 + i); CHECK(*(long*)&CHANNEL(c).TextureSets[i].Blends == TextureWord(c, i, 1), c * 100 + i); }
    }
    for (i = 0; i < 20; ++i) CHECK(((float*)&OUT.ScreenEffectParams.RadialBlur)[i] == 300 + used + i, i);
    for (i = 0; i < 4; ++i) CHECK(((float*)&OUT.ScreenEffectParams.Displacement)[i] == 400 + used + i, i);
    if (!update) CHECK(!memcmp(before, g_environmentWords, (char*)&OUT - (char*)g_environmentWords), 0);   // the two states stay as they are
    CHECK(!memcmp((char*)before + sizeof(CEnvironment) - 28, (char*)g_environmentWords + sizeof(CEnvironment) - 28, 28), 0);   // and what stands behind the result
}
int main()
{
    for (int i = 0; i < 80; ++i) g_slots[i] = (void*)OtherSlot;
    g_slots[61] = (void*)SetFilter; g_display[11] = g_engine; g_main[10] = g_display;
    Run(0.25f, 0.25f, true, true); Run(0.5f, 0.5f, false, false); Run(0.0f, 0.0f, false, false); Run(1.0f, 1.0f, false, true);
    Run(1.75f, 1.0f, false, false); Run(-3.0f, 0.0f, false, false); Run(0.0625f, 0.0625f, false, false); Run(0.9375f, 0.9375f, false, false);
    printf(g_fails ? "FAIL %d\n" : "006b42f0_TEST PASS\n", g_fails); return g_fails != 0;
}
