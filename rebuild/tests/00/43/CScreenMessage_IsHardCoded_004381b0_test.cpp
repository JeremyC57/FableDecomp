// Behaviour test for 0x004381B0 NPlayerGui::CScreenMessage::IsHardCoded. It links the row's object.
// True only when the text starts with "(HC)". The marker and the converted text are each destroyed once, the converted text first.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@IsHardCoded@4=?IsHardCoded@CScreenMessage@NPlayerGui@@QBE_NXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@ToCharString@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unexpected")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_Unexpected")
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
extern "C" long __cdecl _ftol2() { Unexpected(); return 0; }
struct Data { const char* Chars; long Length; };
struct Message { Data* Text; long Frames, Characters, Lines; };
// CDefinitionManager::GetDef<CPlayerGuiDef>, defined here because the linker does not take an alternate name for it
class CCharString; class CPlayerGuiDef; template <class T> class CDefPointer;
class CDefinitionManager { public: template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
template <class T> bool CDefinitionManager::GetDef(const CCharString& name, CDefPointer<const T>* out) const
{
    Unexpected();
    return false;
}
template bool CDefinitionManager::GetDef<CPlayerGuiDef>(const CCharString&, CDefPointer<const CPlayerGuiDef>*) const;
extern "C" bool __fastcall IsHardCoded(const Message* message);

static Message g_message;
static Data g_marker;
static int g_markers, g_converted, g_destroyed, g_bad;
extern "C" const char g_nullChar = 0;
extern "C" void* __fastcall StringConstructor(Data** string, int, const char* text, long length)
{
    ++g_markers;
    if (length != -1 || std::strcmp(text, "(HC)") != 0) g_bad = 1;
    g_marker.Chars = text; g_marker.Length = 4; *string = &g_marker;
    return string;
}
extern "C" Data** __fastcall ToCharString(Data** text, int, Data** result) { ++g_converted; if (text != &g_message.Text) g_bad = 1; *result = *text; return result; }
extern "C" void __fastcall StringDestructor(Data** string) { if (*string != (g_destroyed ? &g_marker : g_message.Text)) g_bad = 1; ++g_destroyed; }

static bool Run(const char* chars, bool expected)
{
    Data data = { chars, chars ? (long)std::strlen(chars) : 0 };
    g_message.Text = chars ? &data : 0;
    g_markers = g_converted = g_destroyed = 0;
    return IsHardCoded(&g_message) == expected && g_markers == 1 && g_converted == 1 && g_destroyed == 2 && !g_bad;
}

int main()
{
    static char output[1024];
    std::setvbuf(stdout, output, _IOFBF, sizeof output);   // so that printf needs no malloc
    g_watch = true;
    static const struct { const char* Text; bool HardCoded; } cases[] = { { "(HC)Press a button", true }, { "(HC)", true }, { "(HC", false }, { " (HC)", false }, { "(hc)", false }, { "Hello", false }, { "", false }, { 0, false } };
    for (int i = 0; i < 8; ++i) if (!Run(cases[i].Text, cases[i].HardCoded)) { std::printf("004381b0_TEST FAIL case %d\n", i); return 1; }
    std::printf("004381b0_TEST PASS\n");
    return 0;
}
