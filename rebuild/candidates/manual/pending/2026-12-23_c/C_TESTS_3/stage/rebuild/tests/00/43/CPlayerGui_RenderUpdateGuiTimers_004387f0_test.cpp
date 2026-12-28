// Behaviour test for 0x004387F0 CPlayerGui::RenderUpdateGuiTimers. It links the row's object; UpdateTimer (0x00437500) is the object's own.
// One frame of 0.0625 s. The GUI's timer runs with 0.5 s both ways, the seven stat bars with the definition's times (+0x4E4 opening, +0x4F0 closing), the quest info with
// +0x584 both ways and only while it is not closed; its mini-mode timer always opens, and only in the mini mode. Every other word stays.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@RenderUpdateGuiTimers@12=?RenderUpdateGuiTimers@CPlayerGui@@ABEXABVCInterpolationInfoSet@CInterpolationInfo@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_g_guiDef")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unexpected")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Clear@CDrawQuestInfo@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clear@CSubtitleRenderer@@QAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FormatStringForArea@CPlayerGui@@SIXABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFont@CFontManager@@QAE?AV?$CCountedPointer@VCFontBank@@@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PFontManager@@3PAVCFontManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GFAXToVX@@YIMM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetVVisibleTelevisionScreenArea@CDisplayManager@@QBE?AVC2DBoxF@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GPDisplayManager@@3PAVCDisplayManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CDrawQuickAccessIcons@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CDrawGuildSeal@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CDrawAutoPickups@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CDrawStatUpdates@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CDrawDamage@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CDrawPerceivers@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CDrawMeleeActionButtonEffects@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CDrawQuestInfo@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateCrime@CPlayerGui@@AAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateMorality@CPlayerGui@@AAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateRenown@CPlayerGui@@AAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateMoney@CPlayerGui@@AAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CSubtitleRenderer@@QAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Update@CManager@NHeroInformationScreens@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearGui@CPlayerGui@@QAEXXZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
// The C library has these functions too, and its own definition wins over an alternate name, so the test defines them. malloc is watched from the
// first line of main on; before that the start of the program uses it.
static bool g_watch;
extern "C" void* __cdecl malloc(size_t size) { if (g_watch) Unexpected(); return std::calloc(1, size); }
extern "C" int __cdecl strncmp(const char*, const char*, size_t) { Unexpected(); return 0; }
extern "C" long __cdecl _ftol2() { Unexpected(); return 0; }
extern "C" void __fastcall RenderUpdateGuiTimers(void* gui, int, const float* set);
enum { OPEN, CLOSED, OPENING, CLOSING };

// the definition: found by its name in the definition manager and kept in CPlayerGui::PGuiDef
static long g_def[0xA00 / 4];
extern "C" void* g_guiDef = 0;
static int g_manager, g_loads, g_strings, g_bad;
extern "C" void* __fastcall StringConstructor(void** string, int, const char* text, long length) { if (length != -1) g_bad = 1; ++g_strings; *string = (void*)text; return string; }
extern "C" void __fastcall StringDestructor(void**) { --g_strings; }
extern "C" void* __fastcall GetManager() { return &g_manager; }
// CDefinitionManager::GetDef<CPlayerGuiDef>, defined here because the linker does not take an alternate name for it
class CCharString; class CPlayerGuiDef; template <class T> class CDefPointer;
class CDefinitionManager { public: template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
template <class T> bool CDefinitionManager::GetDef(const CCharString& name, CDefPointer<const T>* out) const
{
    ++g_loads;
    if (this != (void*)&g_manager || std::strcmp(*(const char* const*)&name, "PLAYER_GUI_PC") != 0 || (void*)out != &g_guiDef) g_bad = 1;
    *(void**)out = g_def;
    return true;
}
template bool CDefinitionManager::GetDef<CPlayerGuiDef>(const CCharString&, CDefPointer<const CPlayerGuiDef>*) const;
union Word { long L; float F; void* P; };
static Word g_gui[0x340 / 4], g_guiBefore[0x340 / 4], g_bars[7][0x40 / 4], g_barsBefore[7][0x40 / 4], g_quest[0x40 / 4], g_questBefore[0x40 / 4];

static bool Same(const Word* now, const Word* before, int words, int a, int b, int c)
{
    for (int i = 0; i < words; ++i) if (i * 4 != a && i * 4 != b && i * 4 != c && now[i].L != before[i].L) { std::printf("word +0x%x changed\n", i * 4); return false; }
    return true;
}

static bool Run(long guiMode, float guiTimer, long questMode, float questTimer, bool mini, float miniTimer)
{
    std::memset(g_gui, 0xAB, sizeof g_gui); std::memset(g_bars, 0xAB, sizeof g_bars); std::memset(g_quest, 0xAB, sizeof g_quest);
    ((float*)g_def)[0x4E4 / 4] = 0.25f; ((float*)g_def)[0x4F0 / 4] = 1.0f; ((float*)g_def)[0x584 / 4] = 0.125f;
    g_gui[0x294 / 4].L = guiMode; g_gui[0x298 / 4].F = 0.5f;
    for (int i = 0; i < 7; ++i) {
        g_gui[(0x2CC + 8 * i) / 4].P = g_bars[i];
        g_bars[i][0x28 / 4].L = i & 1 ? CLOSING : OPENING; g_bars[i][0x2C / 4].F = 0.25f + i / 64.0f;
    }
    g_gui[0x1C8 / 4].P = g_quest;
    g_quest[0x28 / 4].L = questMode; g_quest[0x2C / 4].F = 0.25f; g_quest[0x30 / 4].F = 0.125f; *(bool*)&g_quest[0x34 / 4] = mini;
    std::memcpy(g_guiBefore, g_gui, sizeof g_gui); std::memcpy(g_barsBefore, g_bars, sizeof g_bars); std::memcpy(g_questBefore, g_quest, sizeof g_quest);
    float set[2] = { 0.0625f, 100.0f };
    RenderUpdateGuiTimers(g_gui, 0, set);
    if (g_gui[0x294 / 4].L != guiMode || g_gui[0x298 / 4].F != guiTimer) return false;
    for (int i = 0; i < 7; ++i)
        if (g_bars[i][0x28 / 4].L != (i & 1 ? CLOSING : OPENING) || g_bars[i][0x2C / 4].F != 0.25f + i / 64.0f + (i & 1 ? -0.0625f : 0.25f)) return false;
    if (g_quest[0x28 / 4].L != questMode || g_quest[0x2C / 4].F != questTimer || g_quest[0x30 / 4].F != miniTimer) return false;
    for (int i = 0; i < 7; ++i) if (!Same(g_bars[i], g_barsBefore[i], 16, 0x28, 0x2C, 0x2C)) return false;
    return Same(g_gui, g_guiBefore, 0x340 / 4, 0x294, 0x298, 0x298) && Same(g_quest, g_questBefore, 16, 0x28, 0x2C, 0x30) && g_loads == 1 && g_strings == 0 && !g_bad;
}

int main()
{
    static char output[1024];
    std::setvbuf(stdout, output, _IOFBF, sizeof output);   // so that printf needs no malloc
    g_watch = true;
    if (!Run(OPENING, 0.625f, OPENING, 0.75f, true, 0.625f)) { std::printf("004387f0_TEST FAIL opening\n"); return 1; }
    if (!Run(CLOSING, 0.375f, OPEN, 0.25f, true, 0.625f)) { std::printf("004387f0_TEST FAIL mini mode with an open quest info\n"); return 1; }
    if (!Run(OPEN, 0.5f, OPENING, 0.75f, false, 0.125f)) { std::printf("004387f0_TEST FAIL no mini mode\n"); return 1; }
    if (!Run(CLOSED, 0.5f, CLOSED, 0.25f, true, 0.125f)) { std::printf("004387f0_TEST FAIL closed quest info\n"); return 1; }
    std::printf("004387f0_TEST PASS\n");
    return 0;
}
