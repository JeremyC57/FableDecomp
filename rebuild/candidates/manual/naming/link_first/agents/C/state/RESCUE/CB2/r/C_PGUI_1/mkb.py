R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PGUI_1/'
STR='''//@S ??0CCharString@@QAE@PBDJ@Z @StringConstructor@16
//@S ??1CCharString@@QAE@XZ @StringDestructor@4
'''
DEFS=STR+'''//@S ?Get@CGameDefinitionManager@@SIAAV1@XZ @GetManager@0
//@S ?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A _g_guiDef
'''
DEF='''// the definition: found by its name in the definition manager and kept in CPlayerGui::PGuiDef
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
'''
NODEF='''// CDefinitionManager::GetDef<CPlayerGuiDef>, defined here because the linker does not take an alternate name for it
class CCharString; class CPlayerGuiDef; template <class T> class CDefPointer;
class CDefinitionManager { public: template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
template <class T> bool CDefinitionManager::GetDef(const CCharString& name, CDefPointer<const T>* out) const
{
    Unexpected();
    return false;
}
template bool CDefinitionManager::GetDef<CPlayerGuiDef>(const CCharString&, CDefPointer<const CPlayerGuiDef>*) const;
'''
B={}
B['00437500']='''// Behaviour test for 0x00437500 CPlayerGui::UpdateTimer. It links the row's object.
// An opening timer grows by time / opening time, a closing one falls by time / closing time, the two resting modes leave it. At or below 0 the mode is closed (1) and
// the timer 0; at or above 1 the mode is open (0) and the timer 1.
//@T ?UpdateTimer@CPlayerGui@@ABEXABVCInterpolationInfoSet@CInterpolationInfo@@MMAAW4EPlayerGuiMode@@AAM@Z @UpdateTimer@28
extern "C" void __fastcall UpdateTimer(const void* gui, int, const float* set, float openingTime, float closingTime, long* mode, float* timer);
enum { OPEN, CLOSED, OPENING, CLOSING };

'''+NODEF+'''
static bool Step(long mode, float timer, long newMode, float newTimer)
{
    float set[2] = { 0.25f, 100.0f };                      // the time since the last rendered frame, and the interpolation, which is not used
    UpdateTimer(0, 0, set, 2.0f, 4.0f, &mode, &timer);     // one step: +0.125 opening, -0.0625 closing
    if (mode == newMode && timer == newTimer) return true;
    std::printf("FAIL mode=%ld timer=%f\\n", mode, timer);
    return false;
}

int main()
{
    if (!Step(OPENING, 0.5f, OPENING, 0.625f) || !Step(CLOSING, 0.5f, CLOSING, 0.4375f)) return 1;
    if (!Step(OPEN, 0.5f, OPEN, 0.5f) || !Step(CLOSED, 0.5f, CLOSED, 0.5f)) return 1;
    if (!Step(OPENING, 0.875f, OPEN, 1.0f) || !Step(OPENING, 0.95f, OPEN, 1.0f)) return 1;       // exactly 1, and above 1
    if (!Step(CLOSING, 0.0625f, CLOSED, 0.0f) || !Step(CLOSING, 0.03f, CLOSED, 0.0f)) return 1;  // exactly 0, and below 0
    if (!Step(OPEN, 0.0f, CLOSED, 0.0f) || !Step(CLOSED, 1.5f, OPEN, 1.0f)) return 1;            // the ends count in every mode
    std::printf("PASS CPlayerGui::UpdateTimer 0x00437500\\n");
    return 0;
}
'''
B['00438020']='''// Behaviour test for 0x00438020, the constructor of NPlayerGui::CScreenMessage. It links the row's object.
// The text is copied, the two numbers are stored, and LinesInText is 1 plus the newlines that are not the last character. The one converted text is destroyed again.
//@T ??0CScreenMessage@NPlayerGui@@QAE@ABVCWideString@@JJ@Z @Construct@20
//@S ??0CWideString@@QAE@ABV0@@Z @CopyText@12
//@S ?ToCharString@CWideString@@QBE?AVCCharString@@XZ @ToCharString@12
//@S ?GetLength@CWideString@@QBEJXZ @GetLength@4
//@S ??1CCharString@@QAE@XZ @StringDestructor@4
//@S ?NullChar@CCharString@@1DB _g_nullChar
struct Data { const char* Chars; long Length; };
struct Message { Data* Text; long Frames, Characters, Lines; };
'''+NODEF+'''extern "C" Message* __fastcall Construct(Message* message, int, Data** text, long frames, long characters);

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
    static const struct { const char* Text; long Lines; } cases[] = { { "one line", 1 }, { "two\\nlines", 2 }, { "newline last\\n", 1 }, { "\\n\\n", 2 }, { "\\na\\n\\nb", 4 }, { "\\n", 1 }, { "", 1 }, { 0, 1 } };
    for (int i = 0; i < 8; ++i) if (!Run(cases[i].Text, cases[i].Lines)) { std::printf("00438020_TEST FAIL case %d\\n", i); return 1; }
    std::printf("00438020_TEST PASS\\n");
    return 0;
}
'''
B['004381b0']='''// Behaviour test for 0x004381B0 NPlayerGui::CScreenMessage::IsHardCoded. It links the row's object.
// True only when the text starts with "(HC)". The marker and the converted text are each destroyed once, the converted text first.
//@T ?IsHardCoded@CScreenMessage@NPlayerGui@@QBE_NXZ @IsHardCoded@4
//@S ??0CCharString@@QAE@PBDJ@Z @StringConstructor@16
//@S ??1CCharString@@QAE@XZ @StringDestructor@4
//@S ?ToCharString@CWideString@@QBE?AVCCharString@@XZ @ToCharString@12
//@S ?NullChar@CCharString@@1DB _g_nullChar
//@K _strncmp
struct Data { const char* Chars; long Length; };
struct Message { Data* Text; long Frames, Characters, Lines; };
'''+NODEF+'''extern "C" bool __fastcall IsHardCoded(const Message* message);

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
    static const struct { const char* Text; bool HardCoded; } cases[] = { { "(HC)Press a button", true }, { "(HC)", true }, { "(HC", false }, { " (HC)", false }, { "(hc)", false }, { "Hello", false }, { "", false }, { 0, false } };
    for (int i = 0; i < 8; ++i) if (!Run(cases[i].Text, cases[i].HardCoded)) { std::printf("004381b0_TEST FAIL case %d\\n", i); return 1; }
    std::printf("004381b0_TEST PASS\\n");
    return 0;
}
'''
B['00438570']='''// Behaviour test for 0x00438570 CPlayerGui::PeekGuiDef. It links the row's object.
// The first call loads the definition "PLAYER_GUI_PC" into CPlayerGui::PGuiDef; the second gives it back without a load.
//@T ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ @PeekGuiDef@0
'''+DEFS+'''extern "C" void* __fastcall PeekGuiDef();

'''+DEF+'''
int main()
{
    if (PeekGuiDef() != g_def || g_loads != 1 || g_strings != 0 || g_guiDef != g_def || g_bad) { std::printf("FAIL first call\\n"); return 1; }
    if (PeekGuiDef() != g_def || g_loads != 1 || g_bad) { std::printf("FAIL second call\\n"); return 1; }
    int other;
    g_guiDef = &other;
    if (PeekGuiDef() != &other || g_loads != 1) { std::printf("FAIL other definition\\n"); return 1; }
    std::printf("_global_00438570_TEST PASS\\n");
    return 0;
}
'''
B['00438770']='''// Behaviour test for 0x00438770 NPlayerGui::CScreenMessage::Update. It links the row's object.
// One frame less to show; the characters shown grow by the definition's number (+0x90C) and stay between 0 and the length of the text. The definition is loaded once.
//@T ?Update@CScreenMessage@NPlayerGui@@QAEXXZ @Update@4
//@S ?GetLength@CWideString@@QBEJXZ @GetLength@4
'''+DEFS+'''struct Message { long Text, Frames, Characters, Lines; };
extern "C" void __fastcall Update(Message* message);

'''+DEF+'''static Message g_message;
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
    if (!Step(4, 3, 7) || !Step(7, 3, 10) || !Step(9, 3, 10) || !Step(-5, 3, 0) || !Step(2, -2, 0) || !Step(1, 0, 1)) { std::printf("00438770_TEST FAIL characters %ld\\n", g_message.Characters); return 1; }
    std::printf("00438770_TEST PASS\\n");
    return 0;
}
'''
B['004387f0']='''// Behaviour test for 0x004387F0 CPlayerGui::RenderUpdateGuiTimers. It links the row's object; UpdateTimer (0x00437500) is the object's own.
// One frame of 0.0625 s. The GUI's timer runs with 0.5 s both ways, the seven stat bars with the definition's times (+0x4E4 opening, +0x4F0 closing), the quest info with
// +0x584 both ways and only while it is not closed; its mini-mode timer always opens, and only in the mini mode. Every other word stays.
//@T ?RenderUpdateGuiTimers@CPlayerGui@@ABEXABVCInterpolationInfoSet@CInterpolationInfo@@@Z @RenderUpdateGuiTimers@12
'''+DEFS+'''extern "C" void __fastcall RenderUpdateGuiTimers(void* gui, int, const float* set);
enum { OPEN, CLOSED, OPENING, CLOSING };

'''+DEF+'''union Word { long L; float F; void* P; };
static Word g_gui[0x340 / 4], g_guiBefore[0x340 / 4], g_bars[7][0x40 / 4], g_barsBefore[7][0x40 / 4], g_quest[0x40 / 4], g_questBefore[0x40 / 4];

static bool Same(const Word* now, const Word* before, int words, int a, int b, int c)
{
    for (int i = 0; i < words; ++i) if (i * 4 != a && i * 4 != b && i * 4 != c && now[i].L != before[i].L) { std::printf("word +0x%x changed\\n", i * 4); return false; }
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
    if (!Run(OPENING, 0.625f, OPENING, 0.75f, true, 0.625f)) { std::printf("004387f0_TEST FAIL opening\\n"); return 1; }
    if (!Run(CLOSING, 0.375f, OPEN, 0.25f, true, 0.625f)) { std::printf("004387f0_TEST FAIL mini mode with an open quest info\\n"); return 1; }
    if (!Run(OPEN, 0.5f, OPENING, 0.75f, false, 0.125f)) { std::printf("004387f0_TEST FAIL no mini mode\\n"); return 1; }
    if (!Run(CLOSED, 0.5f, CLOSED, 0.25f, true, 0.125f)) { std::printf("004387f0_TEST FAIL closed quest info\\n"); return 1; }
    std::printf("004387f0_TEST PASS\\n");
    return 0;
}
'''
AB='''static long g_buttons[5];
static long g_gui[0x340 / 4];

static void SetUp()
{
    for (int i = 0; i < 0x340 / 4; ++i) g_gui[i] = 0x01010101;
    for (int i = 0; i < 5; ++i) g_buttons[i] = 40 + i;
    g_gui[0x254 / 4] = (long)&g_buttons[1];
    g_def[0x7FC / 4] = 0x10000; g_def[0x800 / 4] = 0x10000 + 3 * 0x5C;       // three buttons of 0x5C bytes in the definition
}
'''
B['00438990']='''// Behaviour test for 0x00438990 CPlayerGui::GetAbilityButton. It links the row's object.
// Inside the definition's table of buttons (+0x7FC .. +0x800, 0x5C bytes each) the function returns the word of the GUI's own list (+0x254); outside it returns 0.
//@T ?GetAbilityButton@CPlayerGui@@QAEJJ@Z @GetAbilityButton@12
'''+DEFS+'''extern "C" long __fastcall GetAbilityButton(void* gui, int, long index);

'''+DEF+AB+'''
int main()
{
    static const long expected[5] = { 0, 41, 42, 43, 0 };
    SetUp();
    if (GetAbilityButton(g_gui, 0, -1) != 0 || g_loads != 0) { std::printf("00438990_TEST FAIL index -1\\n"); return 1; }    // no definition is needed for it
    for (long i = -1; i < 4; ++i) if (GetAbilityButton(g_gui, 0, i) != expected[i + 1]) { std::printf("00438990_TEST FAIL index %ld\\n", i); return 1; }
    if (g_loads != 1 || g_strings != 0 || g_bad) { std::printf("00438990_TEST FAIL definition\\n"); return 1; }
    std::printf("00438990_TEST PASS\\n");
    return 0;
}
'''
B['00438a20']='''// Behaviour test for 0x00438A20 CPlayerGui::SetAbilityButton. It links the row's object.
// Inside the definition's table of buttons (+0x7FC .. +0x800, 0x5C bytes each) the word of the GUI's own list (+0x254) is set; outside nothing is written.
//@T ?SetAbilityButton@CPlayerGui@@QAEXJJ@Z @SetAbilityButton@16
'''+DEFS+'''extern "C" void __fastcall SetAbilityButton(void* gui, int, long index, long button);

'''+DEF+AB+'''
int main()
{
    for (long i = -1; i < 4; ++i) {
        SetUp();
        SetAbilityButton(g_gui, 0, i, 99);
        for (long k = 0; k < 5; ++k)
            if (g_buttons[k] != (k == i + 1 && i >= 0 && i < 3 ? 99 : 40 + k)) { std::printf("00438a20_TEST FAIL index %ld word %ld\\n", i, k); return 1; }
        if (g_loads != (i < 0 ? 0 : 1) || g_strings != 0 || g_bad) { std::printf("00438a20_TEST FAIL definition\\n"); return 1; }
    }
    std::printf("00438a20_TEST PASS\\n");
    return 0;
}
'''
B['00438aa0']='''// Behaviour test for 0x00438AA0 CPlayerGui::AddScreenMessage. It links the row's object; the constructor of CScreenMessage (0x00438020) is the object's own.
// The left edge of the visible area is moved in to the definition's margin (+0x8E0, converted), the text is formatted for that area with the definition's font (+0x8F8),
// and one message goes to the end of the list (+0x328): the formatted text, frames per second * seconds (+0x908), the characters per frame (+0x90C) and its lines.
// Every text is destroyed as often as it is made, except the one the list keeps; the font's count block is deleted once, and only with the last reference.
//@T ?AddScreenMessage@CPlayerGui@@QAEXABVCWideString@@@Z @AddScreenMessage@12
//@S ?GPDisplayManager@@3PAVCDisplayManager@@A _g_display
//@S ?PFontManager@@3PAVCFontManager@@A _g_fonts
//@S ?ConstantFPS@CMainGameComponent@@1JA _g_framesPerSecond
//@S ?GetVVisibleTelevisionScreenArea@CDisplayManager@@QBE?AVC2DBoxF@@XZ @GetArea@12
//@S ?GFAXToVX@@YIMM@Z @ConvertX@4
//@S ?GetFont@CFontManager@@QAE?AV?$CCountedPointer@VCFontBank@@@@ABVCCharString@@@Z @GetFont@16
//@S ?FormatStringForArea@CPlayerGui@@SIXABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@@Z @Format@16
//@S ??0CWideString@@QAE@XZ @TextConstructor@4
//@S ??0CWideString@@QAE@ABV0@@Z @CopyText@12
//@S ??1CWideString@@QAE@XZ @TextDestructor@4
//@S ?ToCharString@CWideString@@QBE?AVCCharString@@XZ @ToCharString@12
//@S ?GetLength@CWideString@@QBEJXZ @GetLength@4
//@S ?NullChar@CCharString@@1DB _g_nullChar
//@K _malloc __ftol2
'''+DEFS+'''struct Data { const char* Chars; long Length; };
struct Area { float Left, Top, Right, Bottom; };
struct Node { Node* Next; Node* Previous; Data* Text; long Frames, Characters, Lines; };
struct Count { long References; void (__fastcall* Delete)(void*); void* Object; };
struct Font { void* Object; Count* Info; };
extern "C" void __fastcall AddScreenMessage(void* gui, int, Data** text);

'''+DEF+'''static int g_displayObject, g_fontsObject, g_fontObject;
extern "C" void* g_display = &g_displayObject;
extern "C" void* g_fonts = &g_fontsObject;
extern "C" long g_framesPerSecond = 30;
extern "C" const char g_nullChar = 0;
static Data g_given = { "given", 5 }, g_formatted = { "two\\nlines", 9 };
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
    if (!Run(40, 80, 2.5f, 75, 1)) { std::printf("00438aa0_TEST FAIL margin inside the area\\n"); return 1; }
    if (!Run(4, 10, 1.05f, 31, 0)) { std::printf("00438aa0_TEST FAIL margin outside the area\\n"); return 1; }
    std::printf("00438aa0_TEST PASS\\n");
    return 0;
}
'''
subs=[('m','?UpdateMoney@CPlayerGui@@AAEXXZ','UpdateMoney','g_gui'),('r','?UpdateRenown@CPlayerGui@@AAEXXZ','UpdateRenown','g_gui'),('o','?UpdateMorality@CPlayerGui@@AAEXXZ','UpdateMorality','g_gui'),('c','?UpdateCrime@CPlayerGui@@AAEXXZ','UpdateCrime','g_gui'),
('Q','?Update@CDrawQuestInfo@NPlayerGui@@QAEXXZ','UpdateQuestInfo','&g_draw[0]'),('B','?Update@CDrawMeleeActionButtonEffects@NPlayerGui@@QAEXXZ','UpdateButtonEffects','&g_draw[1]'),('P','?Update@CDrawPerceivers@NPlayerGui@@QAEXXZ','UpdatePerceivers','&g_draw[2]'),
('D','?Update@CDrawDamage@NPlayerGui@@QAEXXZ','UpdateDamage','&g_draw[3]'),('S','?Update@CDrawStatUpdates@NPlayerGui@@QAEXXZ','UpdateStatUpdates','&g_draw[4]'),('A','?Update@CDrawAutoPickups@NPlayerGui@@QAEXXZ','UpdateAutoPickups','&g_draw[5]'),
('G','?Update@CDrawGuildSeal@NPlayerGui@@QAEXXZ','UpdateGuildSeal','&g_draw[6]'),('I','?Update@CDrawQuickAccessIcons@NPlayerGui@@QAEXXZ','UpdateQuickAccessIcons','&g_draw[7]'),
('h','?Update@CManager@NHeroInformationScreens@@QAEXXZ','UpdateScreens','&g_draw[8]'),('x','?ClearGui@CPlayerGui@@QAEXXZ','ClearGui','g_gui')]
B['0043a080']='''// Behaviour test for 0x0043A080 CPlayerGui::Update. It links the row's object; CScreenMessage::Update (0x00438770) is the object's own.
// (1) A change of DrawGui (+0x290 against +0x291) starts the opening of a closed GUI unless it is forced closed (+0x29C), and closes and clears an open or opening one.
// (2) The screens manager and the subtitles are updated always, the four stats and the eight drawers only when the game is not paused, the quest info only with a living hero.
// (3) Script texts older than the previous frame leave their list. (4) Every message ages; finished ones leave the list, and the loop ends when the lines shown reach +0x904.
//@T ?Update@CPlayerGui@@QAEX_N@Z @Update@12
'''+''.join('//@S %s @%s@4\n'%(s,n) for _,s,n,_ in subs)+'''//@S ?Update@CSubtitleRenderer@@QAEX_N@Z @UpdateSubtitles@12
//@S ?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ @GetMainPlayer@4
//@S ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ @GetPItem@4
//@S ?GetFrame@CWorld@@SIJXZ @GetFrame@0
//@S ?GetLength@CWideString@@QBEJXZ @GetLength@4
//@S ??1CWideString@@QAE@XZ @TextDestructor@4
'''+DEFS+'''struct Node { Node* Next; Node* Previous; long Word[6]; };      // a message: text, frames, characters, lines; a script text: text, position, colour, font name, frame
extern "C" void __fastcall Update(void* gui, int, bool paused);

'''+DEF.replace('extern "C" void __fastcall StringDestructor(void**) { --g_strings; }','static long* g_nameDestroyed;\nextern "C" void __fastcall StringDestructor(void** string) { --g_strings; g_nameDestroyed = (long*)string; }')+'''static long g_gui[0x340 / 4];
static long g_draw[9], g_player[0x40 / 4], g_playerManager;
static unsigned char g_hero[0xA0];
static void* g_heroPointer;
static char g_log[64];
static bool g_paused;
static void Note(char c, bool good) { char s[2] = { c, 0 }; if (std::strlen(g_log) < 60) std::strcat(g_log, s); if (!good) g_bad = 1; }
'''+''.join('extern "C" void __fastcall %s(void* object) { Note(\'%s\', object == %s); }\n'%(n,c,o) for c,_,n,o in subs)+'''extern "C" void __fastcall UpdateSubtitles(void* object, int, bool paused) { Note('s', object == (char*)g_gui + 0x18 && paused == g_paused); }
extern "C" void* __fastcall GetMainPlayer(void* manager) { if (manager != &g_playerManager) g_bad = 1; return g_player; }
extern "C" void* __fastcall GetPItem(void* pointer) { if (pointer != (char*)g_player + 0x34) g_bad = 1; return g_heroPointer; }
extern "C" long __fastcall GetFrame() { return 100; }
extern "C" long __fastcall GetLength(void*) { return 50; }

// the lists: a node must lose its text (and a script text its font name) once, and then be freed once
static Node g_scriptHead, g_script[3], g_messageHead, g_message[4];
static int g_scriptTexts[3], g_scriptFrees[3], g_messageTexts[4], g_messageFrees[4];
extern "C" void __fastcall TextDestructor(void* text)
{
    for (int i = 0; i < 3; ++i) if (text == g_script[i].Word) { ++g_scriptTexts[i]; if (g_nameDestroyed != &g_script[i].Word[4]) g_bad = 1; ++g_strings; return; }
    for (int i = 0; i < 4; ++i) if (text == g_message[i].Word) { ++g_messageTexts[i]; return; }
    g_bad = 1;
}
extern "C" void __cdecl free(void* block)
{
    for (int i = 0; i < 3; ++i) if (block == &g_script[i]) { ++g_scriptFrees[i]; if (!g_scriptTexts[i]) g_bad = 1; return; }
    for (int i = 0; i < 4; ++i) if (block == &g_message[i]) { ++g_messageFrees[i]; if (!g_messageTexts[i]) g_bad = 1; return; }
}
static void Link(Node& head, Node* nodes, int count)
{
    head.Next = head.Previous = &head;
    for (int i = 0; i < count; ++i) { nodes[i].Next = &head; nodes[i].Previous = head.Previous; head.Previous->Next = &nodes[i]; head.Previous = &nodes[i]; }
}
static bool Holds(Node& head, Node* nodes, const char* which)
{
    Node* node = &head;
    for (; *which; ++which) { Node* next = &nodes[*which - '0']; if (node->Next != next || next->Previous != node) return false; node = next; }
    return node->Next == &head && head.Previous == node;
}
static void SetUp()
{
    static const int slots[9] = { 0x1C8, 0x220, 0x1B8, 0x1C0, 0x1A8, 0x1B0, 0x1D0, 0x1D8, 0x32C };
    std::memset(g_gui, 0, sizeof g_gui);
    for (int i = 0; i < 9; ++i) g_gui[slots[i] / 4] = (long)&g_draw[i];
    g_gui[8 / 4] = (long)&g_playerManager; g_gui[0x324 / 4] = (long)&g_scriptHead; g_gui[0x328 / 4] = (long)&g_messageHead;
    g_gui[0x298 / 4] = 7;
    g_def[0x904 / 4] = 100; g_def[0x90C / 4] = 2;
    Link(g_scriptHead, g_script, 0); Link(g_messageHead, g_message, 0);
    std::memset(g_scriptTexts, 0, sizeof g_scriptTexts); std::memset(g_scriptFrees, 0, sizeof g_scriptFrees);
    std::memset(g_messageTexts, 0, sizeof g_messageTexts); std::memset(g_messageFrees, 0, sizeof g_messageFrees);
    g_strings = 0; g_nameDestroyed = 0; g_log[0] = 0;
}

static bool Mode(bool draw, bool old, long mode, bool forced, long newMode, long newTimer, const char* log)
{
    SetUp();
    unsigned char* flags = (unsigned char*)g_gui;
    flags[0x290] = draw; flags[0x291] = old; flags[0x29C] = forced; g_gui[0x294 / 4] = mode;
    g_paused = true;
    Update(g_gui, 0, true);
    return !std::strcmp(g_log, log) && g_gui[0x294 / 4] == newMode && g_gui[0x298 / 4] == newTimer && flags[0x290] == (int)draw && flags[0x291] == (int)draw && flags[0x29C] == (int)forced && !g_bad;
}
static bool Drawers(void* hero, unsigned char state, const char* log)
{
    SetUp();
    g_heroPointer = hero; g_hero[0x91] = state; g_paused = false;
    Update(g_gui, 0, false);
    return !std::strcmp(g_log, log) && !g_bad;
}

int main()
{
    enum { OPEN, CLOSED, OPENING, CLOSING };
    if (!Mode(true, false, CLOSED, false, OPENING, 7, "hs") || !Mode(true, false, CLOSED, true, CLOSED, 7, "hs") || !Mode(true, false, CLOSING, false, CLOSING, 7, "hs")
        || !Mode(false, true, OPEN, false, CLOSED, 0, "xhs") || !Mode(false, true, OPENING, false, CLOSED, 0, "xhs") || !Mode(false, true, CLOSING, false, CLOSING, 7, "hs")
        || !Mode(false, true, CLOSED, false, CLOSED, 7, "hs") || !Mode(true, true, CLOSED, false, CLOSED, 7, "hs") || !Mode(false, false, OPEN, false, OPEN, 7, "hs")) {
        std::printf("0043a080_TEST FAIL mode, log %s\\n", g_log); return 1;
    }
    if (!Drawers(g_hero, 0xFE, "hsmrocQBPDSAGI") || !Drawers(g_hero, 0x01, "hsmrocBPDSAGI") || !Drawers(0, 0, "hsmrocBPDSAGI")) { std::printf("0043a080_TEST FAIL drawers, log %s\\n", g_log); return 1; }

    // the current frame is 100: a text of frame 98 is too old, those of 99 and 100 stay
    SetUp(); g_paused = true;
    g_script[0].Word[5] = 98; g_script[1].Word[5] = 99; g_script[2].Word[5] = 100; Link(g_scriptHead, g_script, 3);
    Update(g_gui, 0, true);
    if (!Holds(g_scriptHead, g_script, "12") || g_scriptTexts[0] != 1 || g_scriptFrees[0] != 1 || g_scriptTexts[1] || g_scriptFrees[1] || g_scriptTexts[2] || g_scriptFrees[2] || g_strings != 0 || g_bad) { std::printf("0043a080_TEST FAIL script texts\\n"); return 1; }

    // four messages: the first ends now, the next two have 2 and 3 lines, which is the definition's most, so the fourth is not reached
    SetUp(); g_def[0x904 / 4] = 5;
    static const long frames[4] = { 1, 5, 6, 1 }, lines[4] = { 9, 2, 3, 1 };
    for (int i = 0; i < 4; ++i) { g_message[i].Word[1] = frames[i]; g_message[i].Word[2] = 10; g_message[i].Word[3] = lines[i]; }
    Link(g_messageHead, g_message, 4);
    Update(g_gui, 0, true);
    if (!Holds(g_messageHead, g_message, "123") || g_messageTexts[0] != 1 || g_messageFrees[0] != 1 || g_messageTexts[3] || g_messageFrees[3]
        || g_message[1].Word[1] != 4 || g_message[1].Word[2] != 12 || g_message[2].Word[1] != 5 || g_message[3].Word[1] != 1 || g_message[3].Word[2] != 10 || g_bad) { std::printf("0043a080_TEST FAIL most lines\\n"); return 1; }
    // with room for more the fourth is reached, and it ends
    g_def[0x904 / 4] = 6;
    Update(g_gui, 0, true);
    if (!Holds(g_messageHead, g_message, "12") || g_messageTexts[3] != 1 || g_messageFrees[3] != 1 || g_messageTexts[0] != 1 || g_messageFrees[0] != 1 || g_message[1].Word[1] != 3 || g_message[2].Word[1] != 4 || g_loads != 1 || g_bad) { std::printf("0043a080_TEST FAIL last message\\n"); return 1; }
    std::printf("0043a080_TEST PASS\\n");
    return 0;
}
'''
B['0043a380']='''// Behaviour test for 0x0043A380 CPlayerGui::InitialActivate. It links the row's object.
// The subtitles and the quest info are cleared, the values of the five stat bars (+0x2CC .. +0x2EC) are marked as not initialised (+8), the two lists of alphas (+0x260,
// +0x26C) get one value for each button of the definition (0x5C bytes each), 1.0 for the new ones, the stat updates are marked as not initialised (+0x30), OldDrawGui is true.
//@T ?InitialActivate@CPlayerGui@@QAEXXZ @InitialActivate@4
//@S ?Clear@CSubtitleRenderer@@QAEX_N@Z @ClearSubtitles@12
//@S ?Clear@CDrawQuestInfo@NPlayerGui@@QAEXXZ @ClearQuestInfo@4
//@S ?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z @Resize@16
'''+DEFS+'''struct Floats { float* Start; float* Finish; float* End; };
extern "C" void __fastcall InitialActivate(void* gui);

'''+DEF+'''static long g_gui[0x340 / 4];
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
    if (g_subtitles != 1 || g_questInfos != 1 || g_loads != 1 || g_strings != 0 || g_bad) { std::printf("0043a380_TEST FAIL calls\\n"); return 1; }
    for (int i = 0; i < 5; ++i) for (int k = 0; k < 0x40; ++k) if (g_bars[i][k] != (k == 8 ? 0 : 0xAB)) { std::printf("0043a380_TEST FAIL stat bar %d byte %d\\n", i, k); return 1; }
    for (int k = 0; k < 0x40; ++k) if (g_statUpdates[k] != (k == 0x30 ? 0 : 0xAB)) { std::printf("0043a380_TEST FAIL stat updates\\n"); return 1; }
    if (ability->Start != alphas[0] || ability->Finish != alphas[0] + 3 || alphas[0][0] != 0.25f || alphas[0][1] != 1.0f || alphas[0][2] != 1.0f || alphas[0][3] != 0) { std::printf("0043a380_TEST FAIL ability alphas\\n"); return 1; }
    if (quick->Start != alphas[1] || quick->Finish != alphas[1] + 3 || alphas[1][0] != 0.5f || alphas[1][2] != 0.5f) { std::printf("0043a380_TEST FAIL quick access alphas\\n"); return 1; }
    if (((unsigned char*)g_gui)[0x291] != 1 || ((unsigned char*)g_gui)[0x290] != 0xAB) { std::printf("0043a380_TEST FAIL OldDrawGui\\n"); return 1; }
    std::printf("0043a380_TEST PASS\\n");
    return 0;
}
'''
B['0043cb60']='''// Behaviour test for 0x0043CB60, the deleting destructor of CTBaseSingletonNoDefaultAlloc<CPlayerGui>. It links the row's object.
// The first word becomes the class table, whose slot 0 is this function, the rest stays; the object is returned, and with bit 0 of the flag it is freed once.
//@T ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z @Destroy@12
extern "C" void* __fastcall Destroy(void* object, int, unsigned int flags);

static void* g_freed;
static int g_frees;
void operator delete(void* block) { ++g_frees; g_freed = block; }

int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) {
        void* object[2] = { 0, &object[0] };
        g_frees = 0; g_freed = 0;
        if (Destroy(object, 0, flags) != object || g_frees != (int)(flags & 1) || g_freed != (flags & 1 ? (void*)object : 0)) { std::printf("0043cb60_TEST FAIL flags %u\\n", flags); return 1; }
        if (!object[0] || *(void**)object[0] != (void*)&Destroy || object[1] != &object[0]) { std::printf("0043cb60_TEST FAIL class table\\n"); return 1; }
    }
    std::printf("0043cb60_TEST PASS\\n");
    return 0;
}
'''
for a,t in B.items(): open(R+'b/%s.cpp'%a,'w').write(t)
