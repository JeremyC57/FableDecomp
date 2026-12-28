// Behaviour test for 0x00438020, the constructor of NPlayerGui::CScreenMessage. It links the row's object.
// The text is copied, the two numbers are stored, and LinesInText is 1 plus the newlines that are not the last character. The one converted text is destroyed again.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@20=??0CScreenMessage@NPlayerGui@@QAE@ABVCWideString@@JJ@Z")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@ToCharString@12")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=@GetLength@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unexpected")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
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
extern "C" int __cdecl strncmp(const char*, const char*, size_t) { Unexpected(); return 0; }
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
extern "C" Message* __fastcall Construct(Message* message, int, Data** text, long frames, long characters);

static Data** g_text;
static int g_copies, g_converted, g_destroyed, g_bad;
extern "C" const char g_nullChar = 0;
extern "C" void* __fastcall CopyText(Data** to, int, Data** from) { ++g_copies; if (from != g_text) g_bad = 1; *to = *from; return to; }
extern "C" Data** __fastcall ToCharString(Data** text, int, Data** result) { ++g_converted; if (text != g_text) g_bad = 1; *result = *text; return result; }
extern "C" long __fastcall GetLength(Data** text) { if (text != g_text) g_bad = 1; return *text ? (*text)->Length : 0; }
extern "C" void __fastcall StringDestructor(Data** text) { ++g_destroyed; if (*text != *g_text) g_bad = 1; }

static bool Run(const char* chars, long lines)
{
    Data data = { chars, chars ? (long)std::strlen(chars) : 0 };
    Data* text = chars ? &data : 0;
    Message m[3];
    std::memset(m, 0xAB, sizeof m);
    g_text = &text; g_copies = g_converted = g_destroyed = 0;
    if (Construct(&m[1], 0, &text, 90, 7) != &m[1]) return false;
    if (m[1].Text != text || m[1].Frames != 90 || m[1].Characters != 7 || m[1].Lines != lines) return false;
    for (int i = 0; i < (int)sizeof m[0]; ++i) if (((unsigned char*)&m[0])[i] != 0xAB || ((unsigned char*)&m[2])[i] != 0xAB) return false;
    return g_copies == 1 && g_converted == 1 && g_destroyed == 1 && !g_bad;
}

int main()
{
    static char output[1024];
    std::setvbuf(stdout, output, _IOFBF, sizeof output);   // so that printf needs no malloc
    g_watch = true;
    static const struct { const char* Text; long Lines; } cases[] = { { "one line", 1 }, { "two\nlines", 2 }, { "newline last\n", 1 }, { "\n\n", 2 }, { "\na\n\nb", 4 }, { "\n", 1 }, { "", 1 }, { 0, 1 } };
    for (int i = 0; i < 8; ++i) if (!Run(cases[i].Text, cases[i].Lines)) { std::printf("00438020_TEST FAIL case %d\n", i); return 1; }
    std::printf("00438020_TEST PASS\n");
    return 0;
}
