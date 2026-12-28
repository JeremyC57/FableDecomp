// Behaviour test for 0x0043A380 CPlayerGui::InitialActivate. It links the row's object.
// The subtitles and the quest info are cleared, the values of the five stat bars (+0x2CC .. +0x2EC) are marked as not initialised (+8), the two lists of alphas (+0x260,
// +0x26C) get one value for each button of the definition (0x5C bytes each), 1.0 for the new ones, the stat updates are marked as not initialised (+0x30), OldDrawGui is true.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@InitialActivate@4=?InitialActivate@CPlayerGui@@QAEXXZ")
#pragma comment(linker, "/alternatename:?Clear@CSubtitleRenderer@@QAEX_N@Z=@ClearSubtitles@12")
#pragma comment(linker, "/alternatename:?Clear@CDrawQuestInfo@NPlayerGui@@QAEXXZ=@ClearQuestInfo@4")
#pragma comment(linker, "/alternatename:?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z=@Resize@16")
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
struct Floats { float* Start; float* Finish; float* End; };
extern "C" void __fastcall InitialActivate(void* gui);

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
static long g_gui[0x340 / 4];
static unsigned char g_bars[5][0x40], g_statUpdates[0x40];
static long g_quest;
static int g_subtitles, g_questInfos;
extern "C" void __fastcall ClearSubtitles(void* subtitles, int, bool now) { ++g_subtitles; if (subtitles != (char*)g_gui + 0x18 || now) g_bad = 1; }
extern "C" void __fastcall ClearQuestInfo(void* quest) { ++g_questInfos; if (quest != &g_quest || g_subtitles != g_questInfos) g_bad = 1; }
extern "C" void __fastcall Resize(Floats* floats, int, unsigned int count, const float* value)
{
    if (floats->Finish - floats->Start > (long)count) floats->Finish = floats->Start + count;
    while (floats->Finish - floats->Start < (long)count) *floats->Finish++ = *value;
}

int main()
{
    static char output[1024];
    std::setvbuf(stdout, output, _IOFBF, sizeof output);   // so that printf needs no malloc
    g_watch = true;
    static float alphas[2][8];
    static const int bars[5] = { 0x2CC, 0x2D4, 0x2DC, 0x2E4, 0x2EC };
    std::memset(g_gui, 0xAB, sizeof g_gui); std::memset(g_bars, 0xAB, sizeof g_bars); std::memset(g_statUpdates, 0xAB, sizeof g_statUpdates);
    for (int i = 0; i < 5; ++i) g_gui[bars[i] / 4] = (long)g_bars[i];
    g_gui[0x1C8 / 4] = (long)&g_quest; g_gui[0x1A8 / 4] = (long)g_statUpdates;
    Floats* ability = (Floats*)&g_gui[0x260 / 4];
    Floats* quick = (Floats*)&g_gui[0x26C / 4];
    ability->Start = alphas[0]; ability->Finish = alphas[0] + 1; ability->End = alphas[0] + 8; alphas[0][0] = 0.25f;    // one value: two more are needed
    quick->Start = alphas[1]; quick->Finish = alphas[1] + 5; quick->End = alphas[1] + 8;                                 // five values: two too many
    for (int i = 0; i < 5; ++i) alphas[1][i] = 0.5f;
    g_def[0x7FC / 4] = 0x10000; g_def[0x800 / 4] = 0x10000 + 3 * 0x5C;
    InitialActivate(g_gui);
    if (g_subtitles != 1 || g_questInfos != 1 || g_loads != 1 || g_strings != 0 || g_bad) { std::printf("0043a380_TEST FAIL calls\n"); return 1; }
    for (int i = 0; i < 5; ++i) for (int k = 0; k < 0x40; ++k) if (g_bars[i][k] != (k == 8 ? 0 : 0xAB)) { std::printf("0043a380_TEST FAIL stat bar %d byte %d\n", i, k); return 1; }
    for (int k = 0; k < 0x40; ++k) if (g_statUpdates[k] != (k == 0x30 ? 0 : 0xAB)) { std::printf("0043a380_TEST FAIL stat updates\n"); return 1; }
    if (ability->Start != alphas[0] || ability->Finish != alphas[0] + 3 || alphas[0][0] != 0.25f || alphas[0][1] != 1.0f || alphas[0][2] != 1.0f || alphas[0][3] != 0) { std::printf("0043a380_TEST FAIL ability alphas\n"); return 1; }
    if (quick->Start != alphas[1] || quick->Finish != alphas[1] + 3 || alphas[1][0] != 0.5f || alphas[1][2] != 0.5f) { std::printf("0043a380_TEST FAIL quick access alphas\n"); return 1; }
    if (((unsigned char*)g_gui)[0x291] != 1 || ((unsigned char*)g_gui)[0x290] != 0xAB) { std::printf("0043a380_TEST FAIL OldDrawGui\n"); return 1; }
    std::printf("0043a380_TEST PASS\n");
    return 0;
}
