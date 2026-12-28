// Behaviour test for 0x00438AA0 CPlayerGui::AddScreenMessage. It links the row's object; the constructor of CScreenMessage (0x00438020) is the object's own.
// The left edge of the visible area is moved in to the definition's margin (+0x8E0, converted), the text is formatted for that area with the definition's font (+0x8F8),
// and one message goes to the end of the list (+0x328): the formatted text, frames per second * seconds (+0x908), the characters per frame (+0x90C) and its lines.
// Every text is destroyed as often as it is made, except the one the list keeps; the font's count block is deleted once, and only with the last reference.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@AddScreenMessage@12=?AddScreenMessage@CPlayerGui@@QAEXABVCWideString@@@Z")
#pragma comment(linker, "/alternatename:?GPDisplayManager@@3PAVCDisplayManager@@A=_g_display")
#pragma comment(linker, "/alternatename:?PFontManager@@3PAVCFontManager@@A=_g_fonts")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_framesPerSecond")
#pragma comment(linker, "/alternatename:?GetVVisibleTelevisionScreenArea@CDisplayManager@@QBE?AVC2DBoxF@@XZ=@GetArea@12")
#pragma comment(linker, "/alternatename:?GFAXToVX@@YIMM@Z=@ConvertX@4")
#pragma comment(linker, "/alternatename:?GetFont@CFontManager@@QAE?AV?$CCountedPointer@VCFontBank@@@@ABVCCharString@@@Z=@GetFont@16")
#pragma comment(linker, "/alternatename:?FormatStringForArea@CPlayerGui@@SIXABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@@Z=@Format@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@TextConstructor@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@TextDestructor@4")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=@ToCharString@12")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=@GetLength@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_g_guiDef")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Clear@CDrawQuestInfo@NPlayerGui@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clear@CSubtitleRenderer@@QAEX_N@Z=_Unexpected")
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
// The C library has these functions too, and its own definition wins over an alternate name, so the test defines them.
extern "C" int __cdecl strncmp(const char*, const char*, size_t) { Unexpected(); return 0; }
struct Data { const char* Chars; long Length; };
struct Area { float Left, Top, Right, Bottom; };
struct Node { Node* Next; Node* Previous; Data* Text; long Frames, Characters, Lines; };
struct Count { long References; void (__fastcall* Delete)(void*); void* Object; };
struct Font { void* Object; Count* Info; };
extern "C" void __fastcall AddScreenMessage(void* gui, int, Data** text);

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
static int g_displayObject, g_fontsObject, g_fontObject;
extern "C" void* g_display = &g_displayObject;
extern "C" void* g_fonts = &g_fontsObject;
extern "C" long g_framesPerSecond = 30;
extern "C" const char g_nullChar = 0;
static Data g_given = { "given", 5 }, g_formatted = { "two\nlines", 9 };
static Data* g_text = &g_given;
static Count g_count;
static float g_left;
static int g_texts, g_formats, g_fontDeletes, g_blockDeletes;

void operator delete(void* block) { ++g_blockDeletes; if (block != &g_count) g_bad = 1; }
extern "C" Area* __fastcall GetArea(void* display, int, Area* area) { if (display != &g_displayObject) g_bad = 1; area->Left = 10; area->Top = 20; area->Right = 600; area->Bottom = 400; return area; }
extern "C" float __fastcall ConvertX(float x) { return x * 2; }
static void __fastcall DeleteFont(void* object) { ++g_fontDeletes; if (object != &g_fontObject || g_blockDeletes) g_bad = 1; }
extern "C" Font* __fastcall GetFont(void* fonts, int, Font* font, void* name)
{
    if (fonts != &g_fontsObject || name != (char*)g_def + 0x8F8) g_bad = 1;
    ++g_count.References; font->Object = &g_fontObject; font->Info = &g_count;
    return font;
}
extern "C" void* __fastcall TextConstructor(Data** text) { ++g_texts; *text = 0; return text; }
extern "C" void* __fastcall CopyText(Data** to, int, Data** from) { ++g_texts; *to = *from; return to; }
extern "C" void __fastcall TextDestructor(Data**) { --g_texts; }
extern "C" Data** __fastcall ToCharString(Data** text, int, Data** result) { ++g_strings; *result = *text; return result; }
extern "C" long __fastcall GetLength(Data** text) { return *text ? (*text)->Length : 0; }
extern "C" void __fastcall Format(const Area* area, void* font, Data** text, Data** out)
{
    ++g_formats;
    if (area->Left != g_left || area->Top != 20 || area->Right != 600 || area->Bottom != 400 || font != &g_fontObject || text != &g_text || *out != 0) g_bad = 1;
    *out = &g_formatted;
}

static bool Run(float margin, float left, float seconds, long frames, long references)
{
    static long gui[0x340 / 4];
    Node head, first;
    head.Next = head.Previous = &first; first.Next = first.Previous = &head;
    gui[0x328 / 4] = (long)&head;
    ((float*)g_def)[0x8E0 / 4] = margin; ((float*)g_def)[0x908 / 4] = seconds; g_def[0x90C / 4] = 3;
    g_count.References = references; g_count.Delete = &DeleteFont; g_count.Object = &g_fontObject;
    g_left = left; g_texts = g_formats = g_fontDeletes = g_blockDeletes = 0;
    AddScreenMessage(gui, 0, &g_text);
    Node* added = head.Previous;
    if (head.Next != &first || first.Previous != &head || first.Next != added || added == &first || added->Previous != &first || added->Next != &head) return false;
    if (added->Text != &g_formatted || added->Frames != frames || added->Characters != 3 || added->Lines != 2) return false;
    if (g_texts != 1 || g_strings != 0 || g_formats != 1 || g_loads != 1 || g_bad || gui[0x328 / 4] != (long)&head) return false;
    int last = references == 0;
    return g_count.References == references && g_fontDeletes == last && g_blockDeletes == last;
}

int main()
{
    if (!Run(40, 80, 2.5f, 75, 1)) { std::printf("00438aa0_TEST FAIL margin inside the area\n"); return 1; }
    if (!Run(4, 10, 1.05f, 31, 0)) { std::printf("00438aa0_TEST FAIL margin outside the area\n"); return 1; }
    std::printf("00438aa0_TEST PASS\n");
    return 0;
}
