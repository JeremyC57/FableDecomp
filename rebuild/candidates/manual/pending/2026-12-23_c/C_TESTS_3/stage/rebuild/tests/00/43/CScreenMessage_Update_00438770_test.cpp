// Behaviour test for 0x00438770 NPlayerGui::CScreenMessage::Update. It links the row's object.
// One frame less to show; the characters shown grow by the definition's number (+0x90C) and stay between 0 and the length of the text. The definition is loaded once.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Update@4=?Update@CScreenMessage@NPlayerGui@@QAEXXZ")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=@GetLength@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_g_guiDef")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unexpected")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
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
struct Message { long Text, Frames, Characters, Lines; };
extern "C" void __fastcall Update(Message* message);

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
static Message g_message;
extern "C" long __fastcall GetLength(void* text) { if (text != &g_message.Text) g_bad = 1; return 10; }

static bool Step(long characters, long perFrame, long expected)
{
    g_message.Text = 5; g_message.Frames = 20; g_message.Characters = characters; g_message.Lines = 3;
    g_def[0x90C / 4] = perFrame;
    Update(&g_message);
    return g_message.Text == 5 && g_message.Frames == 19 && g_message.Characters == expected && g_message.Lines == 3 && g_loads == 1 && g_strings == 0 && !g_bad;
}

int main()
{
    static char output[1024];
    std::setvbuf(stdout, output, _IOFBF, sizeof output);   // so that printf needs no malloc
    g_watch = true;
    if (!Step(4, 3, 7) || !Step(7, 3, 10) || !Step(9, 3, 10) || !Step(-5, 3, 0) || !Step(2, -2, 0) || !Step(1, 0, 1)) { std::printf("00438770_TEST FAIL characters %ld\n", g_message.Characters); return 1; }
    std::printf("00438770_TEST PASS\n");
    return 0;
}
