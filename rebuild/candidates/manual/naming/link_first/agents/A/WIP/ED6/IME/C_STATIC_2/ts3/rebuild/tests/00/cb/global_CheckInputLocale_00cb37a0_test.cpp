// Behaviour test for 0x00CB37A0 ImeUi.cpp CheckInputLocale. It runs the row's own object, the whole unit ImeUi.cpp: the indicator, the vertical candidates, the code
// page and the lead bytes per keyboard, then the functions that read the same file statics after it. Only the functions of Windows are stand-ins.
#include "engine/ImeUiInputContext.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:__imp__PostQuitMessage@4=_gNone")
#pragma comment(linker, "/alternatename:__imp__TranslateMessage@4=_gNone")
#pragma comment(linker, "/alternatename:__imp__GetMessageA@16=_gNone")
#pragma comment(linker, "/alternatename:__imp__DispatchMessageA@4=_gNone")
#pragma comment(linker, "/alternatename:__imp__PeekMessageA@20=_gNone")
#pragma comment(linker, "/alternatename:__imp__RegCloseKey@4=_gNone")
#pragma comment(linker, "/alternatename:__imp__RegQueryValueExA@24=_gNone")
#pragma comment(linker, "/alternatename:__imp__RegOpenKeyExA@20=_gNone")
#pragma comment(linker, "/alternatename:__imp__CoUninitialize@0=_gNone")
#pragma comment(linker, "/alternatename:__imp__CoCreateInstance@20=_gNone")
#pragma comment(linker, "/alternatename:__imp__CoInitialize@4=_gNone")
#pragma comment(linker, "/alternatename:__imp__SendMessageA@16=_gNone")
#pragma comment(linker, "/alternatename:__imp__PostMessageA@16=_gNone")
#pragma comment(linker, "/alternatename:__imp__GetFocus@0=_gNone")
#pragma comment(linker, "/alternatename:__imp__GetAsyncKeyState@4=_gNone")
#pragma comment(linker, "/alternatename:__imp__GetCaretBlinkTime@0=_gNone")
#pragma comment(linker, "/alternatename:__imp__SendMessageW@16=_gNone")
#pragma comment(linker, "/alternatename:__imp__IsWindowUnicode@4=_gNone")
#pragma comment(linker, "/alternatename:_ImmGetCandidateListA@16=_none")
#pragma comment(linker, "/alternatename:_ImmGetCompositionStringA@16=_none")
#pragma comment(linker, "/alternatename:_ImmSetConversionStatus@12=_none")
#pragma comment(linker, "/alternatename:_ImmAssociateContext@8=_none")
#pragma comment(linker, "/alternatename:_ImmGetCandidateListW@16=_none")
#pragma comment(linker, "/alternatename:_ImmGetCompositionStringW@16=_none")
#pragma comment(linker, "/alternatename:_CLSID_TF_LangBarMgr=_gZero")
#pragma comment(linker, "/alternatename:_IID_ITfLangBarMgr=_gZero")
typedef unsigned short TCHAR; typedef long LONG;
struct tagCANDIDATELIST { DWORD dwSize, dwStyle, dwCount, dwSelection, dwPageStart, dwPageSize, dwOffset[1]; };
struct tagMSG { HWND hwnd; UINT message, wParam; LONG lParam; DWORD time; POINT pt; };
struct SImeHotKey { bool m_bCtrl, m_bShift, m_bAlt; UINT m_uVk; };
struct _SkinCompStr { DWORD color[5]; };
static void stop(int line) { std::printf("line %d: wrong call\n", line); std::exit(9); }
extern "C" void none() { std::printf("unexpected call\n"); std::exit(9); }
extern "C" void* gNone; void* gNone = (void*)none; extern "C" int gZero[4]; int gZero[4];

// the functions of ImeUi.cpp under test
extern bool g_bInitialized; extern UINT (__stdcall* _GetReadingString)(HIMC, UINT, LPWSTR, PINT, BOOL*, UINT*);
void __fastcall CheckInputLocale();                                             // 0x00CB37A0
void __fastcall CheckToggleState();                                             // 0x00CB47C0
DWORD __stdcall GetImeId(UINT index);                                           // 0x00CB28F0
void __stdcall GetReadingString(HWND window);                                   // 0x00CB4340
long __fastcall ImeUi_ProcessMessage(HWND, UINT, UINT, long, bool*);            // 0x00CB48A0
void __fastcall ImeUi_RenderUI(bool attributes, bool others);                   // 0x00CB38E0
bool __fastcall ImeUi_IgnoreHotKey(const tagMSG*);                              // 0x00CB2B90

// its variables with external names
bool g_bReadingWindow, g_bHorizontalReading, g_bInsertMode, bIsSendingKeyMessage, g_bImeEnabled = true, g_bCaretDraw, g_bFinalizeProcessing, g_bIme, g_bChineseIME;
DWORD g_bDisableImeCompletely, g_dwIMELevel = 2, g_dwIMELevelSaved = 2, g_IMECursorBytes, g_IMECursorChars, g_dwState, g_dwPrevFloat, swirl; double lastSwirl;
int g_iReadingError; HWND g_hwndCurr = (HWND)0x100, g_hwndMain; HIMC g_himcOrg; OSVERSIONINFOA g_osi; BYTE LeadByteTable[256], g_szCompAttrString[256];
TCHAR g_szCompositionString[256], g_szCandidate[10][256], g_szReadingString[32], g_szMultiLineCompString[256];
UINT g_uCodePage, g_uCaretBlinkLast, g_uCaretBlinkTime = 0xffffffff, g_screenWidth = 640, g_screenHeight = 480;
SImeHotKey aHotKeys[22]; _SkinCompStr gSkinCompStr; IMEUI_APPEARANCE gSkinIME; CompStringAttribute g_CaretInfo;
static const TCHAR sA[] = { 'A', 0 }, sCHS[] = { 0x4E2D, 0 }, sCHT[] = { 0x7E41, 0 }, sKO[] = { 0xAC00, 0 }, sJA[] = { 0x3042, 0 };
LPCTSTR g_aszIndicator[5] = { sA, sCHS, sCHT, sKO, sJA }; extern LPCTSTR g_pszIndicatior; LPCTSTR g_pszIndicatior = sA;

// Windows
static DWORD gLayout, gAsked, gFileOf, gLocale, gVersion; static const char* gPage = "936"; static int gLayouts, gLocales, gOpen, gNative, gContexts, gNotes;
extern "C" HKL __stdcall GetKeyboardLayout(DWORD thread) { ++gLayouts; if (thread) stop(__LINE__); return (HKL)gLayout; }
static int __stdcall locale_info(DWORD locale, DWORD type, char* text, int size) { ++gLocales; gLocale = locale; if (type != 0x1004 || size != 8) return 0; std::strcpy(text, gPage); return (int)std::strlen(text) + 1; }
static int __stdcall lead_byte(UINT page, BYTE c) { return page == 936 && c >= 0x81 && c <= 0xFE; }
extern "C" int __stdcall ImmIsIME(HKL layout) { gAsked = (DWORD)layout; return (gAsked & 0xffff) != 0x409; }
extern "C" UINT __stdcall ImmGetIMEFileNameA(HKL layout, char* text, UINT) { gFileOf = (DWORD)layout; if (!gVersion) return 0; std::strcpy(text, "TINTLGNT.IME"); return 12; }
extern "C" DWORD __stdcall GetFileVersionInfoSizeA(const char*, DWORD* handle) { *handle = 7; return 64; }
extern "C" int __stdcall GetFileVersionInfoA(const char*, DWORD handle, DWORD size, void* data) { std::memset(data, 0, size); ((DWORD*)data)[2] = gVersion; ((DWORD*)data)[3] = 0x77; return handle == 7 && size == 64; }
extern "C" int __stdcall VerQueryValueA(const void* data, const char*, void** value, UINT* size) { *value = (void*)data; *size = 52; return 1; }
extern "C" HIMC __stdcall ImmGetContext(HWND window) { if (window != g_hwndCurr) stop(__LINE__); ++gContexts; return (HIMC)0x300; }
extern "C" int __stdcall ImmReleaseContext(HWND, HIMC context) { if (context != (HIMC)0x300) stop(__LINE__); --gContexts; return 1; }
extern "C" int __stdcall ImmGetConversionStatus(HIMC, DWORD* mode, DWORD* sentence) { *mode = gNative; *sentence = 0; return 1; }
extern "C" int __stdcall ImmGetOpenStatus(HIMC) { return gOpen; }
extern "C" int __stdcall ImmNotifyIME(HIMC context, DWORD action, DWORD index, DWORD) { if (context != (HIMC)0x300 || (action != 0x15 && action != 0x11)) stop(__LINE__); ++gNotes; return index == 4; }
extern "C" HWND __stdcall ImmGetDefaultIMEWnd(HWND) { return 0; }
extern "C" UINT __stdcall ImmGetVirtualKey(HWND) { return 0x27; }        // the right arrow key
extern "C" short __stdcall GetKeyState(int) { return 0; }

// two of kernel32 that the C library uses too: their import slots get the stand-ins
#pragma comment(linker, "/alternatename:_gLocaleSlot=__imp__GetLocaleInfoA@16")
#pragma comment(linker, "/alternatename:_gLeadSlot=__imp__IsDBCSLeadByteEx@8")
extern "C" void* gLocaleSlot; extern "C" void* gLeadSlot; extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned int, DWORD, DWORD*);
static void put(void** slot, void* function) { DWORD old; if (!VirtualProtect(slot, 4, 4, &old)) stop(__LINE__); *slot = function; }

// the callbacks of ImeUi.cpp
static int gBlocks, gRects; static UINT gPageSize = 3, gSelected; static DWORD gList[64];
static void* __fastcall give(UINT size) { ++gBlocks; return std::malloc(size); }
static void __fastcall take(void* block) { if (block != gList) { --gBlocks; std::free(block); } }
static void __fastcall rect(int, int, int, int, DWORD) { ++gRects; }
static void __fastcall fan(const IMEUI_VERTEX*, UINT count) { if (count != 16) stop(__LINE__); }
static DWORD __fastcall candidates(HIMC, DWORD index, tagCANDIDATELIST** list)        // six words: a, b, c, d, e, f
{
    tagCANDIDATELIST* l = (tagCANDIDATELIST*)gList; std::memset(gList, 0, sizeof(gList)); l->dwSize = sizeof(gList); l->dwCount = 6; l->dwSelection = gSelected; l->dwPageSize = gPageSize;
    for (int i = 0; i < 6; ++i) { l->dwOffset[i] = (DWORD)(128 + 8 * i); *(TCHAR*)((char*)gList + 128 + 8 * i) = (TCHAR)('a' + i); } *list = l; return index ? 0 : sizeof(gList);
}
void* (__fastcall* ImeUiCallback_Malloc)(UINT) = give; void (__fastcall* ImeUiCallback_Free)(void*) = take; void (__fastcall* ImeUiCallback_OnChar)(TCHAR);
void (__fastcall* ImeUiCallback_DrawRect)(int, int, int, int, DWORD) = rect; void (__fastcall* ImeUiCallback_DrawFans)(const IMEUI_VERTEX*, UINT) = fan;
DWORD (__fastcall* _GetCandidateList)(HIMC, DWORD, tagCANDIDATELIST**) = candidates; DWORD (__stdcall* _ImmGetCandidateList)(HIMC, DWORD, tagCANDIDATELIST*, DWORD);
void (__fastcall* _SendCompString)(); LONG (__stdcall* _SendMessage)(HWND, UINT, UINT, LONG); int (__stdcall* _ShowReadingWindow)(HIMC, int); LONG (__stdcall* _ImmGetCompositionString)(HIMC, DWORD, void*, DWORD);
LPINPUTCONTEXT2 (__stdcall* _ImmLockIMC)(HIMC); BOOL (__stdcall* _ImmUnlockIMC)(HIMC); void* (__stdcall* _ImmLockIMCC)(HIMCC); BOOL (__stdcall* _ImmUnlockIMCC)(HIMCC);
struct Font : CImeUiFont_Base        // 8 by 16 per letter
{
    UINT Height; DWORD Color; int Count; TCHAR Text[16][32]; DWORD Colors[16];
    void SetHeight(UINT h) { Height = h; } void SetColor(DWORD c) { Color = c; } void SetPosition(int, int) {}
    void GetTextExtent(LPCTSTR s, DWORD* w, DWORD* h) { *w = 0; while (*s++) *w += 8; *h = 16; }
    void DrawText(LPCTSTR s) { if (Count == 16) stop(__LINE__); Colors[Count] = Color; int i = 0; while ((Text[Count][i] = s[i]) != 0) ++i; ++Count; }
};
static Font gFont, gSymbol; static int gBad;
static void check(int ok, int line) { if (!ok) { ++gBad; std::printf("line %d\n", line); } }
#define CHECK(x) check((x) ? 1 : 0, __LINE__)
static bool is(LPCTSTR s, const char* t) { while (*t) if (*s++ != (TCHAR)*t++) return false; return *s == 0; }
static bool message(UINT m, UINT w) { bool trapped = false; ImeUi_ProcessMessage(g_hwndCurr, m, w, 0, &trapped); return trapped; }
static void render() { gFont.Count = gSymbol.Count = 0; ImeUi_RenderUI(false, true); }
static UINT gWordLen, gWordError; static BOOL gVertical;
static UINT __stdcall reading(HIMC, UINT size, LPWSTR text, PINT error, BOOL* vertical, UINT* most)        // the input editor's own function: wxyz..
{
    *error = (int)gWordError; *vertical = gVertical; *most = 9; for (UINT i = 0; i < size / 1 && i < gWordLen; ++i) text[i] = (TCHAR)('w' + i % 4); return gWordLen;
}

static void locale()        // CheckInputLocale alone
{
    gLayout = 0x08040804; gVersion = 0; CheckInputLocale();                     // zh-CN without an input editor: vertical candidates
    CHECK(g_pszIndicatior == sCHS && g_uCodePage == 936 && gLocale == 0x0804 && LeadByteTable[0x80] == 0 && LeadByteTable[0x81] == 1 && LeadByteTable[0xFE] == 1 && LeadByteTable[0xFF] == 0);
    int locales = gLocales; CheckInputLocale(); CHECK(gLocales == locales && gLayouts == 2);        // the same layout: nothing more
    gLayout = 0x08050804; CheckInputLocale(); CHECK(gLocales == locales + 1 && g_pszIndicatior == sCHS);        // another layout of the same language: again
    gLayout = 0x04110411; gPage = "932"; CheckInputLocale(); CHECK(g_pszIndicatior == sJA && g_uCodePage == 932 && gLocale == 0x0411 && LeadByteTable[0x81] == 0);
    gLayout = 0x04120412; gPage = "0x3B5"; CheckInputLocale(); CHECK(g_pszIndicatior == sKO && g_uCodePage == 949);        // a page in hex
    gLayout = 0x04040404; gPage = "950"; CheckInputLocale(); CHECK(g_pszIndicatior == sCHT && g_uCodePage == 950 && gLocale == 0x0404);
    gLayout = 0x0C040C04; CheckInputLocale(); CHECK(g_pszIndicatior == sA);                     // zh-HK: the indicator of no input editor
    gLayout = 0x04090409; gPage = "1252"; CheckInputLocale(); CHECK(g_pszIndicatior == sA && g_uCodePage == 1252 && LeadByteTable[0x81] == 0);
}
struct Keyboard { DWORD Layout, Version, Id; LPCTSTR Sign; bool Vertical; DWORD Level; bool Chinese; };
static const Keyboard kKeyboards[] = {        // a new layout each time; Id = version and language of the input editor
    { 0x04120412, 0, 0, sKO, false, 3, false }, { 0x04110411, 0, 0, sJA, true, 2, false }, { 0xE0080404, 0x00050001, 0x05010404, sCHT, true, 2, true }, { 0xE00E0804, 0x00040001, 0x04010804, sCHS, false, 2, true },
    { 0x04090409, 0, 0, sA, false, 2, false }, { 0xE0090404, 0x00040002, 0x04020404, sCHT, true, 2, true }, { 0x08040804, 0, 0, sCHS, true, 2, true }, { 0x04120412, 0, 0, sKO, false, 3, false }, { 0x0C040C04, 0, 0, sA, true, 2, true } };
static DWORD gBefore = 0x0409; static bool gUpright = true;
static void keyboard(const Keyboard& k, int n)        // the change of the keyboard, then every function that reads it
{
    gLayout = k.Layout; gVersion = k.Version; gOpen = n & 1; gNative = n & 2 ? 1 : 0; gAsked = gFileOf = 0; int notes = gNotes; message(0x51, 0);        // WM_INPUTLANGCHANGE
    CHECK(gNotes == notes + ((k.Layout & 0x3ff) != (gBefore & 0x3ff) ? 2 : 0)); gBefore = k.Layout;        // another language: the open text is given up
    if (k.Sign != sA || k.Chinese) gUpright = k.Vertical;        // a keyboard without an input editor leaves it as it was
    bool ime = (k.Layout & 0xffff) != 0x409; DWORD state = k.Chinese ? (gNative ? 1 : 2) : (ime && gOpen ? 1 : 0);
    CHECK(g_pszIndicatior == k.Sign && gAsked == k.Layout && gFileOf == k.Layout && g_bIme == ime && g_bChineseIME == k.Chinese && g_dwState == state && g_dwIMELevel == k.Level);
    CHECK(GetImeId(0) == k.Id && GetImeId(1) == (k.Id ? 0x77u : 0u) && GetImeId(2) == 0);
    for (gPageSize = 2; gPageSize < 5; ++gPageSize) for (gSelected = 0; gSelected < 6; ++gSelected) {
        CHECK(message(0x282, 5));        // IMN_OPENCANDIDATE
        bool all = (k.Layout & 0xffff) == 0x804 && k.Id; UINT page = all ? 6 : gPageSize, first = all ? 0 : gSelected / page * page, shown = 6 - first < page ? 6 - first : page, chosen = gSelected - first;
        if ((k.Layout & 0x3ff) == 0x12 || (((k.Layout & 0xffff) == 0x404 || (k.Layout & 0xffff) == 0x804) && !k.Id)) chosen = 0xffffffff;
        for (UINT i = 0; i < 10; ++i) { char t[4] = { (char)('1' + i), gUpright ? ' ' : (char)('a' + first + i), gUpright ? (char)('a' + first + i) : ' ', 0 }; CHECK(is(g_szCandidate[i], i < shown ? t : "")); }
        g_dwIMELevel = 2; gSymbol.Height = 0; render(); g_dwIMELevel = k.Level;
        CHECK(gSymbol.Count == 1 && gSymbol.Text[0][0] == (state == 1 ? k.Sign : sA)[0] && gSymbol.Height == ((k.Layout & 0x3ff) == 0x12 && state ? 32u : 40u));
        // g_dwCount holds all six words, g_uCandPageSize those of a page: as many lines as the page has room for, the chosen one in the other colour
        int lines = 0; for (int i = 0; i < gFont.Count; ++i) if (gFont.Text[i][0]) { CHECK(gFont.Text[i][0] == (TCHAR)('1' + lines)); CHECK((gFont.Colors[i] != 0x123456) == (chosen == (UINT)lines)); ++lines; } CHECK(lines == (int)shown);
        tagMSG m; std::memset(&m, 0, sizeof(m)); m.message = 0x100; m.wParam = 0xE5; CHECK(ImeUi_IgnoreHotKey(&m) == ((k.Layout & 0xffff) == 0x404));        // the right arrow is kept from the CHT editor while the list is open
        CHECK(message(0x282, 4)); CHECK(!ImeUi_IgnoreHotKey(&m) && g_szCandidate[0][0] == 0);        // IMN_CLOSECANDIDATE
        render(); int drawn = 0; for (int i = 0; i < gFont.Count; ++i) drawn += gFont.Text[i][0] != 0; CHECK(drawn == 0);
    }
    _GetReadingString = reading; for (gWordLen = 0; gWordLen < 5; ++gWordLen) for (gWordError = 0; gWordError < 6; ++gWordError) for (gVertical = 0; gVertical < 2; ++gVertical) {
        for (int i = 0; i < 10; ++i) g_szCandidate[i][0] = 0; g_bReadingWindow = false; GetReadingString(g_hwndCurr); CHECK(g_bReadingWindow == (k.Id != 0)); if (!k.Id) continue;
        CHECK(g_bHorizontalReading == !gVertical && (gVertical || g_iReadingError == (gWordError < gWordLen ? (int)gWordError : -1))); char t[6] = "wxyzw"; t[gWordLen] = 0; if (!gVertical) CHECK(is(g_szReadingString, t));
        render(); int lines = 0;
        for (int i = 0; i < gFont.Count; ++i) if (gFont.Text[i][0]) {
            if (gVertical) CHECK(gFont.Text[i][0] == (TCHAR)t[lines] && gFont.Text[i][1] == 0 && (gFont.Colors[i] != 0x123456) == (gWordError == (UINT)lines)); else if (!lines) CHECK(is(gFont.Text[i], t)); else CHECK(gFont.Text[i][0] == (TCHAR)t[gWordError]); ++lines; }
        CHECK(lines == (gVertical ? (int)gWordLen : gWordLen ? 1 + (gWordError < gWordLen) : 0));
    }
    _GetReadingString = 0;
}
int main()
{
    gSkinIME.symbolFont = &gSymbol; gSkinIME.symbolHeight = 48; g_CaretInfo.pFont = &gFont; g_CaretInfo.colorCand = 0x123456; g_CaretInfo.caretX = 20; g_CaretInfo.caretY = 30; g_CaretInfo.margins.right = 100; g_CaretInfo.margins.bottom = 120;
    put(&gLocaleSlot, (void*)locale_info); put(&gLeadSlot, (void*)lead_byte);
    locale(); g_bInitialized = true; for (int n = 0; n < 54; ++n) keyboard(kKeyboards[n < 36 ? (n * 5 + n / 9) % 9 : n % 9], n >> 1);
    CHECK(gContexts == 0 && gBlocks == 0);
    std::printf(gBad ? "00cb37a0_TEST FAIL\n" : "00cb37a0_TEST PASS\n");
    return gBad ? 1 : 0;
}
