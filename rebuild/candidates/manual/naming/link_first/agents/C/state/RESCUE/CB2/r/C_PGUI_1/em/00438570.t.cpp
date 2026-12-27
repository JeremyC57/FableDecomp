// Behaviour test for 0x00438570 CPlayerGui::PeekGuiDef. It links the row's object.
// The first call loads the definition "PLAYER_GUI_PC" into CPlayerGui::PGuiDef; the second gives it back without a load.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@PeekGuiDef@0=?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_g_guiDef")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unexpected")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:_malloc=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:_strncmp=_Unexpected")
#pragma comment(linker, "/alternatename:?FormatStringForArea@CPlayerGui@@SIXABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFont@CFontManager@@QAE?AV?$CCountedPointer@VCFontBank@@@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PFontManager@@3PAVCFontManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:?GFAXToVX@@YIMM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetVVisibleTelevisionScreenArea@CDisplayManager@@QBE?AVC2DBoxF@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GPDisplayManager@@3PAVCDisplayManager@@A=_Unexpected")
#pragma comment(linker, "/alternatename:__ftol2=_Unexpected")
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
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@MV?$allocator@M@std@@@std@@QAEXPAMIABM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Clear@CDrawQuestInfo@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clear@CSubtitleRenderer@@QAEX_N@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void* __fastcall PeekGuiDef();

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

int main()
{
    if (PeekGuiDef() != g_def || g_loads != 1 || g_strings != 0 || g_guiDef != g_def || g_bad) { std::printf("FAIL first call\n"); return 1; }
    if (PeekGuiDef() != g_def || g_loads != 1 || g_bad) { std::printf("FAIL second call\n"); return 1; }
    int other;
    g_guiDef = &other;
    if (PeekGuiDef() != &other || g_loads != 1) { std::printf("FAIL other definition\n"); return 1; }
    std::printf("_global_00438570_TEST PASS\n");
    return 0;
}
