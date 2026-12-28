// Behaviour test for 0x0043A080 CPlayerGui::Update. It links the row's object; CScreenMessage::Update (0x00438770) is the object's own.
// (1) A change of DrawGui (+0x290 against +0x291) starts the opening of a closed GUI unless it is forced closed (+0x29C), and closes and clears an open or opening one.
// (2) The screens manager and the subtitles are updated always, the four stats and the eight drawers only when the game is not paused, the quest info only with a living hero.
// (3) Script texts older than the previous frame leave their list. (4) Every message ages; finished ones leave the list, and the loop ends when the lines shown reach +0x904.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Update@12=?Update@CPlayerGui@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:?UpdateMoney@CPlayerGui@@AAEXXZ=@UpdateMoney@4")
#pragma comment(linker, "/alternatename:?UpdateRenown@CPlayerGui@@AAEXXZ=@UpdateRenown@4")
#pragma comment(linker, "/alternatename:?UpdateMorality@CPlayerGui@@AAEXXZ=@UpdateMorality@4")
#pragma comment(linker, "/alternatename:?UpdateCrime@CPlayerGui@@AAEXXZ=@UpdateCrime@4")
#pragma comment(linker, "/alternatename:?Update@CDrawQuestInfo@NPlayerGui@@QAEXXZ=@UpdateQuestInfo@4")
#pragma comment(linker, "/alternatename:?Update@CDrawMeleeActionButtonEffects@NPlayerGui@@QAEXXZ=@UpdateButtonEffects@4")
#pragma comment(linker, "/alternatename:?Update@CDrawPerceivers@NPlayerGui@@QAEXXZ=@UpdatePerceivers@4")
#pragma comment(linker, "/alternatename:?Update@CDrawDamage@NPlayerGui@@QAEXXZ=@UpdateDamage@4")
#pragma comment(linker, "/alternatename:?Update@CDrawStatUpdates@NPlayerGui@@QAEXXZ=@UpdateStatUpdates@4")
#pragma comment(linker, "/alternatename:?Update@CDrawAutoPickups@NPlayerGui@@QAEXXZ=@UpdateAutoPickups@4")
#pragma comment(linker, "/alternatename:?Update@CDrawGuildSeal@NPlayerGui@@QAEXXZ=@UpdateGuildSeal@4")
#pragma comment(linker, "/alternatename:?Update@CDrawQuickAccessIcons@NPlayerGui@@QAEXXZ=@UpdateQuickAccessIcons@4")
#pragma comment(linker, "/alternatename:?Update@CManager@NHeroInformationScreens@@QAEXXZ=@UpdateScreens@4")
#pragma comment(linker, "/alternatename:?ClearGui@CPlayerGui@@QAEXXZ=@ClearGui@4")
#pragma comment(linker, "/alternatename:?Update@CSubtitleRenderer@@QAEX_N@Z=@UpdateSubtitles@12")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetMainPlayer@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?GetLength@CWideString@@QBEJXZ=@GetLength@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@TextDestructor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_g_guiDef")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unexpected")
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

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
// The C library has these functions too, and its own definition wins over an alternate name, so the test defines them. malloc is watched from the
// first line of main on; before that the start of the program uses it.
static bool g_watch;
extern "C" void* __cdecl malloc(size_t size) { if (g_watch) Unexpected(); return std::calloc(1, size); }
extern "C" int __cdecl strncmp(const char*, const char*, size_t) { Unexpected(); return 0; }
extern "C" long __cdecl _ftol2() { Unexpected(); return 0; }
struct Node { Node* Next; Node* Previous; long Word[6]; };      // a message: text, frames, characters, lines; a script text: text, position, colour, font name, frame
extern "C" void __fastcall Update(void* gui, int, bool paused);

// the definition: found by its name in the definition manager and kept in CPlayerGui::PGuiDef
static long g_def[0xA00 / 4];
extern "C" void* g_guiDef = 0;
static int g_manager, g_loads, g_strings, g_bad;
extern "C" void* __fastcall StringConstructor(void** string, int, const char* text, long length) { if (length != -1) g_bad = 1; ++g_strings; *string = (void*)text; return string; }
static long* g_nameDestroyed;
extern "C" void __fastcall StringDestructor(void** string) { --g_strings; g_nameDestroyed = (long*)string; }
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
static long g_draw[9], g_player[0x40 / 4], g_playerManager;
static unsigned char g_hero[0xA0];
static void* g_heroPointer;
static char g_log[64];
static bool g_paused;
static void Note(char c, bool good) { char s[2] = { c, 0 }; if (std::strlen(g_log) < 60) std::strcat(g_log, s); if (!good) g_bad = 1; }
extern "C" void __fastcall UpdateMoney(void* object) { Note('m', object == g_gui); }
extern "C" void __fastcall UpdateRenown(void* object) { Note('r', object == g_gui); }
extern "C" void __fastcall UpdateMorality(void* object) { Note('o', object == g_gui); }
extern "C" void __fastcall UpdateCrime(void* object) { Note('c', object == g_gui); }
extern "C" void __fastcall UpdateQuestInfo(void* object) { Note('Q', object == &g_draw[0]); }
extern "C" void __fastcall UpdateButtonEffects(void* object) { Note('B', object == &g_draw[1]); }
extern "C" void __fastcall UpdatePerceivers(void* object) { Note('P', object == &g_draw[2]); }
extern "C" void __fastcall UpdateDamage(void* object) { Note('D', object == &g_draw[3]); }
extern "C" void __fastcall UpdateStatUpdates(void* object) { Note('S', object == &g_draw[4]); }
extern "C" void __fastcall UpdateAutoPickups(void* object) { Note('A', object == &g_draw[5]); }
extern "C" void __fastcall UpdateGuildSeal(void* object) { Note('G', object == &g_draw[6]); }
extern "C" void __fastcall UpdateQuickAccessIcons(void* object) { Note('I', object == &g_draw[7]); }
extern "C" void __fastcall UpdateScreens(void* object) { Note('h', object == &g_draw[8]); }
extern "C" void __fastcall ClearGui(void* object) { Note('x', object == g_gui); }
extern "C" void __fastcall UpdateSubtitles(void* object, int, bool paused) { Note('s', object == (char*)g_gui + 0x18 && paused == g_paused); }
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
    static char output[1024];
    std::setvbuf(stdout, output, _IOFBF, sizeof output);   // so that printf needs no malloc
    g_watch = true;
    enum { OPEN, CLOSED, OPENING, CLOSING };
    if (!Mode(true, false, CLOSED, false, OPENING, 7, "hs") || !Mode(true, false, CLOSED, true, CLOSED, 7, "hs") || !Mode(true, false, CLOSING, false, CLOSING, 7, "hs")
        || !Mode(false, true, OPEN, false, CLOSED, 0, "xhs") || !Mode(false, true, OPENING, false, CLOSED, 0, "xhs") || !Mode(false, true, CLOSING, false, CLOSING, 7, "hs")
        || !Mode(false, true, CLOSED, false, CLOSED, 7, "hs") || !Mode(true, true, CLOSED, false, CLOSED, 7, "hs") || !Mode(false, false, OPEN, false, OPEN, 7, "hs")) {
        std::printf("0043a080_TEST FAIL mode, log %s\n", g_log); return 1;
    }
    if (!Drawers(g_hero, 0xFE, "hsmrocQBPDSAGI") || !Drawers(g_hero, 0x01, "hsmrocBPDSAGI") || !Drawers(0, 0, "hsmrocBPDSAGI")) { std::printf("0043a080_TEST FAIL drawers, log %s\n", g_log); return 1; }

    // the current frame is 100: a text of frame 98 is too old, those of 99 and 100 stay
    SetUp(); g_paused = true;
    g_script[0].Word[5] = 98; g_script[1].Word[5] = 99; g_script[2].Word[5] = 100; Link(g_scriptHead, g_script, 3);
    Update(g_gui, 0, true);
    if (!Holds(g_scriptHead, g_script, "12") || g_scriptTexts[0] != 1 || g_scriptFrees[0] != 1 || g_scriptTexts[1] || g_scriptFrees[1] || g_scriptTexts[2] || g_scriptFrees[2] || g_strings != 0 || g_bad) { std::printf("0043a080_TEST FAIL script texts\n"); return 1; }

    // four messages: the first ends now, the next two have 2 and 3 lines, which is the definition's most, so the fourth is not reached
    SetUp(); g_def[0x904 / 4] = 5;
    static const long frames[4] = { 1, 5, 6, 1 }, lines[4] = { 9, 2, 3, 1 };
    for (int i = 0; i < 4; ++i) { g_message[i].Word[1] = frames[i]; g_message[i].Word[2] = 10; g_message[i].Word[3] = lines[i]; }
    Link(g_messageHead, g_message, 4);
    Update(g_gui, 0, true);
    if (!Holds(g_messageHead, g_message, "123") || g_messageTexts[0] != 1 || g_messageFrees[0] != 1 || g_messageTexts[3] || g_messageFrees[3]
        || g_message[1].Word[1] != 4 || g_message[1].Word[2] != 12 || g_message[2].Word[1] != 5 || g_message[3].Word[1] != 1 || g_message[3].Word[2] != 10 || g_bad) { std::printf("0043a080_TEST FAIL most lines\n"); return 1; }
    // with room for more the fourth is reached, and it ends
    g_def[0x904 / 4] = 6;
    Update(g_gui, 0, true);
    if (!Holds(g_messageHead, g_message, "12") || g_messageTexts[3] != 1 || g_messageFrees[3] != 1 || g_messageTexts[0] != 1 || g_messageFrees[0] != 1 || g_message[1].Word[1] != 3 || g_message[2].Word[1] != 4 || g_loads != 1 || g_bad) { std::printf("0043a080_TEST FAIL last message\n"); return 1; }
    std::printf("0043a080_TEST PASS\n");
    return 0;
}
