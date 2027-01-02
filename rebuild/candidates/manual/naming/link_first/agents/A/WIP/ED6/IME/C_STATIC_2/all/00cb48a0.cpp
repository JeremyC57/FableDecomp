// ImeUi_ProcessMessage(HWND,UINT,WPARAM,LPARAM,bool*) -- process IMM composition and candidate events.
// Leaf: ?ImeUi_ProcessMessage@@YIJPAUHWND__@@IIJPA_N@Z
// Flags: /O2 /Oy /W3 /Gr /GS
// Original Microsoft DirectX SDK ImeUi.cpp; Copyright Microsoft Corporation, MIT license.
// Unit: the file ImeUi.cpp. Both PDBs have one object ImeUi.obj, and Fable.exe has its functions in one piece, 0x00CB21A0 to 0x00CB53EF, in this order. The other
//   33 rows of it include this file (Option S thin rows); their heads give the evidence for each function.
// Statics: g_hklCurrent 0x0143E8B8, g_bCandList 0x0143E8AF, g_dwCount 0x0143E688, g_dwSelection 0x0143E618, g_uCandPageSize 0x0143CD50 and g_bVerticalCand 0x013AC748
//   must be one variable each for all of the functions. As separate files each row had its own. The other variables are external names with one definition.
#include "engine/ImeUiInputContext.h"
#include <string.h>
#include <malloc.h>
#include <excpt.h>
typedef long LONG; typedef long LPARAM; typedef long LRESULT; typedef long HRESULT; typedef unsigned long ULONG; typedef unsigned long LCID;
typedef void* HANDLE; typedef void* LPVOID; typedef UINT WPARAM; typedef unsigned short TCHAR; typedef TCHAR* LPTSTR;
struct HKEY__; typedef HKEY__* HKEY;
struct HINSTANCE__; typedef HINSTANCE__* HMODULE;
typedef int (__stdcall* FARPROC)();
struct tagCANDIDATELIST { DWORD dwSize,dwStyle,dwCount,dwSelection,dwPageStart,dwPageSize,dwOffset[1]; };
typedef tagCANDIDATELIST* LPCANDIDATELIST;
struct tagMSG { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; }; typedef tagMSG MSG;
#define COUNTOF(a) (sizeof(a)/sizeof(a[0]))
#define GETLANG() ((unsigned short)((unsigned long)g_hklCurrent & 0xffff))
#define GETPRIMLANG() ((unsigned short)(GETLANG() & 0x3ff))
#define LANG_CHT 0x404
#define LANG_CHS 0x804
#define MAX_CANDLIST 10
#define WM_INPUTLANGCHANGE 0x51
#define WM_IME_SETCONTEXT 0x281
#define WM_IME_STARTCOMPOSITION 0x10d
#define WM_IME_COMPOSITION 0x10f
#define WM_IME_ENDCOMPOSITION 0x10e
#define WM_IME_NOTIFY 0x282
#define WM_IME_CONTROL 0x283
#define WM_KEYDOWN 0x100
#define WM_KEYUP 0x101
#define WM_CHAR 0x102
#define WM_SYSKEYDOWN 0x104
#define WM_SYSKEYUP 0x105
#define VK_BACK 8
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_LEFT 0x25
#define VK_RIGHT 0x27
#define GCS_COMPSTR 8
#define GCS_COMPATTR 0x10
#define GCS_CURSORPOS 0x80
#define GCS_RESULTSTR 0x800
#define IMN_CLOSECANDIDATE 4
#define IMN_OPENCANDIDATE 5
#define IMN_CHANGECANDIDATE 3
#define IMN_SETCONVERSIONMODE 6
#define IMN_SETOPENSTATUS 8
#define IMN_PRIVATE 14
#define IME_CMODE_SOFTKBD 0x80
#define IME_CMODE_SYMBOL 0x400
#define IMC_CLOSESTATUSWINDOW 0x21
#define IMC_OPENSTATUSWINDOW 0x22
#define IMEID_CHT_VER42 0x04020404
#define IMEID_CHT_VER43 0x04030404
#define IMEID_CHT_VER44 0x04040404
#define IMEID_CHT_VER50 0x05000404
#define IMEID_CHT_VER51 0x05010404
#define IMEID_CHT_VER52 0x05020404
#define IMEID_CHT_VER60 0x06000404
#define IMEID_CHS_VER41 0x04010804
#define IMEID_CHS_VER42 0x04020804
#define IMEID_CHS_VER53 0x05030804
// Advisor kit r24 (2026-12-15, RULINGS A4.4; text: Codex's 2026-12-15 answer q7, read as text): the behaviour tests of this row and of its
// thin row 0x00CB2590 include this unit once, defining FABLE_TEST_IMEUI_PLATFORM, which drops the import attribute from the platform
// declarations so the tests' typed __stdcall fixtures link in their place. Without the define (every production build) the declarations
// are the __declspec(dllimport) ones. It also leaves out the functions of ImeUi.cpp that those two tests replace with typed fixtures;
// the tests of the other rows run the object, with all of them.
#ifdef FABLE_TEST_IMEUI_PLATFORM
#define FABLE_IMEUI_IMPORT
#else
#define FABLE_IMEUI_IMPORT __declspec(dllimport)
#endif
#define TRUE 1
#define FALSE 0
#define MAX_PATH 260
#define ERROR_SUCCESS 0L
#define KEY_READ 0x20019
#define HKEY_CURRENT_USER ((HKEY)(unsigned long)0x80000001)
#define GETSUBLANG() ((unsigned short)(GETLANG() >> 10))
#define LANG_CHINESE 0x04
#define LANG_ENGLISH 0x09
#define LANG_JAPANESE 0x11
#define SUBLANG_ENGLISH_US 0x01
#define SUBLANG_CHINESE_TRADITIONAL 0x01
#define SUBLANG_CHINESE_SIMPLIFIED 0x02
#define SORT_DEFAULT 0x0
#define NORM_IGNORECASE 0x00000001
#define CSTR_EQUAL 2
#define LOCALE_IDEFAULTANSICODEPAGE 0x00001004
#define MAKELANGID(p, s) ((((unsigned short)(s)) << 10) | (unsigned short)(p))
#define MAKELCID(lgid, srtid) ((DWORD)((((DWORD)((unsigned short)(srtid))) << 16) | ((DWORD)((unsigned short)(lgid)))))
#define _CHT_HKL ((HKL)(long)0xE0080404)
#define _CHT_HKL2 ((HKL)(long)0xE0090404)
#define _CHT_HKL_NEW_CHANG_JIE ((HKL)0xE0090404)
#define _CHS_HKL ((HKL)(long)0xE00E0804)
#define _CHT_IMEFILENAME1 "TINTLGNT.IME"
#define _CHT_IMEFILENAME2 "CINTLGNT.IME"
#define _CHT_IMEFILENAME3 "MSTCIPHA.IME"
#define _CHS_IMEFILENAME1 "PINTLGNT.IME"
#define _CHS_IMEFILENAME2 "MSSCIPYA.IME"
#define MAKEIMEVERSION(major, minor) ((DWORD)(((BYTE)(major) << 24) | ((BYTE)(minor) << 16)))
#define IMEID_LANG(x) ((x)&0xffff)
#define IMEID_VER(id) ((id) & 0xffff0000)
#define _IsLeadByte(x) (LeadByteTable[(BYTE)(x)])
#define EXCEPTION_STACK_OVERFLOW 0xC00000FDL
#define min(a,b) (((a)<(b))?(a):(b))
#define INDICATOR_NON_IME 0
#define INDICATOR_CHS 1
#define INDICATOR_CHT 2
#define INDICATOR_KOREAN 3
#define INDICATOR_JAPANESE 4
#define NULL 0
#define VER_PLATFORM_WIN32_NT 2
#define CLSCTX_INPROC_SERVER 0x1
#define TF_SFT_HIDDEN 0x00000008
#define TF_SFT_DESKBAND 0x00000800
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
extern "C" HIMC __stdcall ImmGetContext(HWND);
extern "C" int __stdcall ImmReleaseContext(HWND,HIMC);
extern "C" HWND __stdcall ImmGetDefaultIMEWnd(HWND);
extern "C" int __stdcall ImmGetConversionStatus(HIMC,DWORD*,DWORD*);
extern "C" int __stdcall ImmSetConversionStatus(HIMC,DWORD,DWORD);
extern "C" FABLE_IMEUI_IMPORT int __stdcall lstrlenW(const unsigned short*);
extern "C" FABLE_IMEUI_IMPORT unsigned short* __stdcall lstrcpyW(unsigned short*,const unsigned short*);
extern "C" FABLE_IMEUI_IMPORT unsigned short* __stdcall lstrcatW(unsigned short*,const unsigned short*);
extern "C" FABLE_IMEUI_IMPORT short __stdcall GetAsyncKeyState(int);
extern "C" FABLE_IMEUI_IMPORT HWND __stdcall GetFocus();
extern "C" FABLE_IMEUI_IMPORT int __stdcall PostMessageA(HWND,UINT,WPARAM,LPARAM);
extern "C" FABLE_IMEUI_IMPORT LRESULT __stdcall SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin,cos)
extern "C" UINT __stdcall ImmGetIMEFileNameA(HKL,char*,UINT);
extern "C" int __stdcall ImmNotifyIME(HIMC,DWORD,DWORD,DWORD);
extern "C" int __stdcall ImmIsIME(HKL);
extern "C" int __stdcall ImmGetOpenStatus(HIMC);
extern "C" UINT __stdcall ImmGetVirtualKey(HWND);
extern "C" HIMC __stdcall ImmAssociateContext(HWND,HIMC);
extern "C" LONG __stdcall ImmGetCompositionStringA(HIMC,DWORD,void*,DWORD);
extern "C" LONG __stdcall ImmGetCompositionStringW(HIMC,DWORD,void*,DWORD);
extern "C" DWORD __stdcall ImmGetCandidateListA(HIMC,DWORD,LPCANDIDATELIST,DWORD);
extern "C" DWORD __stdcall ImmGetCandidateListW(HIMC,DWORD,LPCANDIDATELIST,DWORD);
extern "C" DWORD __stdcall GetFileVersionInfoSizeA(const char*,DWORD*);
extern "C" int __stdcall GetFileVersionInfoA(const char*,DWORD,DWORD,LPVOID);
extern "C" int __stdcall VerQueryValueA(const void*,const char*,LPVOID*,UINT*);
extern "C" FABLE_IMEUI_IMPORT int __stdcall CompareStringA(LCID,DWORD,const char*,int,const char*,int);
extern "C" FABLE_IMEUI_IMPORT HKL __stdcall GetKeyboardLayout(DWORD);
extern "C" FABLE_IMEUI_IMPORT int __stdcall GetLocaleInfoA(DWORD,DWORD,char*,int);
extern "C" FABLE_IMEUI_IMPORT int __stdcall IsDBCSLeadByteEx(UINT,BYTE);
extern "C" FABLE_IMEUI_IMPORT int __stdcall WideCharToMultiByte(UINT,DWORD,const unsigned short*,int,char*,int,const char*,int*);
extern "C" FABLE_IMEUI_IMPORT int __stdcall MultiByteToWideChar(UINT,DWORD,const char*,int,LPWSTR,int);
extern "C" FABLE_IMEUI_IMPORT char* __stdcall lstrcpyA(char*,const char*);
extern "C" FABLE_IMEUI_IMPORT char* __stdcall lstrcatA(char*,const char*);
extern "C" FABLE_IMEUI_IMPORT int __stdcall lstrlenA(const char*);
extern "C" FABLE_IMEUI_IMPORT LONG __stdcall RegOpenKeyExA(HKEY,const char*,DWORD,DWORD,HKEY*);
extern "C" FABLE_IMEUI_IMPORT LONG __stdcall RegQueryValueExA(HKEY,const char*,DWORD*,DWORD*,BYTE*,DWORD*);
extern "C" FABLE_IMEUI_IMPORT LONG __stdcall RegCloseKey(HKEY);
extern "C" FABLE_IMEUI_IMPORT short __stdcall GetKeyState(int);
extern "C" FABLE_IMEUI_IMPORT DWORD __stdcall GetTickCount();
extern "C" FABLE_IMEUI_IMPORT HMODULE __stdcall LoadLibraryA(const char*);
extern "C" FABLE_IMEUI_IMPORT FARPROC __stdcall GetProcAddress(HMODULE,const char*);
extern "C" FABLE_IMEUI_IMPORT int __stdcall GetVersionExA(OSVERSIONINFOA*);
extern "C" FABLE_IMEUI_IMPORT int __stdcall IsWindowUnicode(HWND);
extern "C" FABLE_IMEUI_IMPORT LRESULT __stdcall SendMessageW(HWND,UINT,WPARAM,LPARAM);
extern "C" FABLE_IMEUI_IMPORT UINT __stdcall GetCaretBlinkTime();
extern "C" FABLE_IMEUI_IMPORT int __stdcall PeekMessageA(MSG*,HWND,UINT,UINT,UINT);
extern "C" FABLE_IMEUI_IMPORT int __stdcall GetMessageA(MSG*,HWND,UINT,UINT);
extern "C" FABLE_IMEUI_IMPORT int __stdcall TranslateMessage(const MSG*);
extern "C" FABLE_IMEUI_IMPORT LRESULT __stdcall DispatchMessageA(const MSG*);
extern "C" FABLE_IMEUI_IMPORT void __stdcall PostQuitMessage(int);
struct _GUID { unsigned long Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
typedef _GUID GUID;
typedef _GUID IID;
typedef _GUID CLSID;
struct IUnknown {
    virtual HRESULT __stdcall QueryInterface(const IID& riid, void** ppvObject) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
};
struct ITfLangBarMgr : public IUnknown {
    virtual HRESULT __stdcall AdviseEventSink(void* pSink, HWND hwnd, DWORD dwFlags, DWORD* pdwCookie) = 0;
    virtual HRESULT __stdcall UnadviseEventSink(DWORD dwCookie) = 0;
    virtual HRESULT __stdcall GetThreadMarshalInterface(DWORD dwThreadId, DWORD dwType, const IID& riid, IUnknown** ppunk) = 0;
    virtual HRESULT __stdcall GetThreadLangBarItemMgr(DWORD dwThreadId, void** pplbi, DWORD* pdwThreadid) = 0;
    virtual HRESULT __stdcall GetInputProcessorProfiles(DWORD dwThreadId, void** ppaip, DWORD* pdwThreadid) = 0;
    virtual HRESULT __stdcall RestoreLastFocus(DWORD* pdwThreadId, BOOL fPrev) = 0;
    virtual HRESULT __stdcall SetModalInput(void* pSink, DWORD dwThreadId, DWORD dwFlags) = 0;
    virtual HRESULT __stdcall ShowFloating(DWORD dwFlags) = 0;
    virtual HRESULT __stdcall GetShowFloatingStatus(DWORD* pdwFlags) = 0;
};
extern "C" FABLE_IMEUI_IMPORT HRESULT __stdcall CoInitialize(void* pvReserved);
extern "C" FABLE_IMEUI_IMPORT HRESULT __stdcall CoCreateInstance(const CLSID& rclsid, IUnknown* pUnkOuter,
                                                                   DWORD dwClsContext, const IID& riid, void** ppv);
extern "C" FABLE_IMEUI_IMPORT void __stdcall CoUninitialize();
extern "C" const CLSID CLSID_TF_LangBarMgr;         // 0x012C0C74 (uuid.lib)
extern "C" const IID   IID_ITfLangBarMgr;           // 0x012C0FF4 (uuid.lib)
struct VS_FIXEDFILEINFO {
    DWORD dwSignature;                     // +0x00
    DWORD dwStrucVersion;                  // +0x04
    DWORD dwFileVersionMS;                 // +0x08
    DWORD dwFileVersionLS;                 // +0x0c
    DWORD dwProductVersionMS, dwProductVersionLS, dwFileFlagsMask, dwFileFlags, dwFileOS, dwFileType, dwFileSubtype,
          dwFileDateMS, dwFileDateLS;
};
bool g_bInitialized;
static bool g_bCandList;
extern bool g_bReadingWindow,g_bHorizontalReading,g_bInsertMode,bIsSendingKeyMessage;
// pass 33 kit g60: ImeUi.cpp file static (DXUT `static bool g_bVerticalCand = true;`; FableWin / Ego_r S_LDATA32), spelt _g_bVerticalCand like g_hklCurrent
static bool g_bVerticalCand = true;    // 0x013AC748
extern DWORD g_bDisableImeCompletely,g_dwIMELevel,g_dwIMELevelSaved,g_IMECursorBytes,g_IMECursorChars;
static DWORD g_dwCount,g_dwSelection;
static UINT g_uCandPageSize;
extern int g_iReadingError;
extern HWND g_hwndCurr;
extern HIMC g_himcOrg;
static HKL g_hklCurrent; // ImeUi.cpp file static: SetImeApi 0x00CB36E0 differs 178v179 with it extern (one spelling, Codex pass 12 landing)
extern TCHAR g_szCompositionString[256],g_szCandidate[10][256],g_szReadingString[32];
extern BYTE g_szCompAttrString[256];
extern LONG (__stdcall* _ImmGetCompositionString)(HIMC,DWORD,void*,DWORD);
extern DWORD (__fastcall* _GetCandidateList)(HIMC,DWORD,LPCANDIDATELIST*);
extern void (__fastcall* _SendCompString)();
extern LRESULT (__stdcall* _SendMessage)(HWND,UINT,WPARAM,LPARAM);
extern void (__fastcall* ImeUiCallback_Free)(void*);
void __fastcall CheckToggleState();
void __fastcall SetImeApi();
void __fastcall ImeUi_FinalizeString(bool);
void __fastcall SetCompStringColor();
DWORD __stdcall GetImeId(UINT uIndex=0);
void __stdcall GetReadingString(HWND hWnd);
extern bool g_bImeEnabled,g_bCaretDraw,g_bFinalizeProcessing,g_bIme,g_bChineseIME;
extern DWORD g_dwState,g_dwPrevFloat,swirl;
extern double lastSwirl;
extern UINT g_uCodePage,g_uCaretBlinkLast,g_uCaretBlinkTime,g_screenWidth,g_screenHeight;
extern HWND g_hwndMain;
extern OSVERSIONINFOA g_osi;
extern BYTE LeadByteTable[256];
extern LPCTSTR g_aszIndicator[5];
extern LPCTSTR g_pszIndicatior;
extern TCHAR g_szMultiLineCompString[256];
struct SImeHotKey { bool m_bCtrl,m_bShift,m_bAlt; UINT m_uVk; };
extern SImeHotKey aHotKeys[22];
struct _SkinCompStr {DWORD colorInput,colorTargetConv,colorConverted,colorTargetNotConv,colorInputErr;};
extern _SkinCompStr gSkinCompStr;
extern IMEUI_APPEARANCE gSkinIME;
extern CompStringAttribute g_CaretInfo;
UINT (__stdcall* _GetReadingString)(HIMC,UINT,LPWSTR,PINT,BOOL*,UINT*);
extern int (__stdcall* _ShowReadingWindow)(HIMC,int);
extern LPINPUTCONTEXT2 (__stdcall *_ImmLockIMC)(HIMC);
extern BOOL (__stdcall *_ImmUnlockIMC)(HIMC);
extern void* (__stdcall *_ImmLockIMCC)(HIMCC);
extern BOOL (__stdcall *_ImmUnlockIMCC)(HIMCC);
extern DWORD (__stdcall* _ImmGetCandidateList)(HIMC,DWORD,LPCANDIDATELIST,DWORD);
extern void (__fastcall* ImeUiCallback_DrawRect)(int,int,int,int,DWORD);
extern void* (__fastcall* ImeUiCallback_Malloc)(UINT);
extern void (__fastcall *ImeUiCallback_DrawFans)(const IMEUI_VERTEX*,UINT);
extern void (__fastcall* ImeUiCallback_OnChar)(unsigned short);
void __fastcall CheckInputLocale();
void __fastcall ImeUi_EnableIme(bool);
#define _ImmGetContext ImmGetContext
#define _ImmReleaseContext ImmReleaseContext
#define _ImmGetConversionStatus ImmGetConversionStatus
#define _ImmSetConversionStatus ImmSetConversionStatus
#define IsNT() (g_osi.dwPlatformId==2)
#define GetCharCount(p) lstrlenW(p)
#define GetCharCountFromBytes(p,n) (n)
inline LRESULT SendKeyMsg(HWND hwnd,UINT msg,WPARAM wp)
{
 bIsSendingKeyMessage=true;
 LRESULT lRc=_SendMessage(hwnd,msg,wp,0);
 bIsSendingKeyMessage=false;
 return lRc;
}
#define SendKeyMsg_DOWN(hwnd,vk) SendKeyMsg(hwnd,WM_KEYDOWN,vk)
#define SendKeyMsg_UP(hwnd,vk) SendKeyMsg(hwnd,WM_KEYUP,vk)

#if defined(FABLE_TEST_IMEUI_PLATFORM) && !defined(_MSC_VER)
#define TEXT(x) FixtureText(x)
#else
#define TEXT(x) L##x
#endif
struct tagSIZE {long cx,cy;}; typedef tagSIZE SIZE;
#define ATTR_INPUT 0
#define ATTR_TARGET_CONVERTED 1
#define ATTR_CONVERTED 2
#define ATTR_TARGET_NOTCONVERTED 3
#define ATTR_INPUT_ERROR 4
#define POSITION_UNINITIALIZED 0

#ifndef FABLE_TEST_IMEUI_PLATFORM
// 0x00CB21A0
static unsigned long _strtoul(const char* psz, char**, int)
{
    if (!psz)
        return 0;

    unsigned long ulRet = 0;
    if (psz[0] == '0' && (psz[1] == 'x' || psz[1] == 'X'))
    {
        psz += 2;
        unsigned long ul = 0;
        while (*psz)
        {
            if ('0' <= *psz && *psz <= '9')
                ul = *psz - '0';
            else if ('A' <= *psz && *psz <= 'F')
                ul = *psz - 'A' + 10;
            else if ('a' <= *psz && *psz <= 'f')
                ul = *psz - 'a' + 10;
            else
                break;
            ulRet = ulRet * 16 + ul;
            psz++;
        }
    }
    else
    {
        while (*psz && ('0' <= *psz && *psz <= '9'))
        {
            ulRet = ulRet * 10 + (*psz - '0');
            psz++;
        }
    }
    return ulRet;
}

// 0x00CB2230
void __fastcall SendCompString_Ansi()
{
    char szCompStr[512];
    if (ImeUiCallback_OnChar)
    {
        for (int i = 0; g_szCompositionString[i]; i++)
            ImeUiCallback_OnChar(g_szCompositionString[i]);
        return;
    }
    int iLen = WideCharToMultiByte(g_uCodePage, 0, g_szCompositionString, -1, szCompStr, sizeof(szCompStr), 0, 0) - 1;
    for (int i = 0; i < iLen; i++)
    {
        SendKeyMsg(g_hwndCurr, 0x0102 /* WM_CHAR */, (unsigned char)szCompStr[i]);
    }
}

// 0x00CB2310
unsigned long __fastcall WA_GetCandidateList(HIMC himc, unsigned long dwIndex, LPCANDIDATELIST* ppCandList)
{
    // Get the candidate list in ANSI, then convert it to Unicode.
    unsigned long dwBufLen = ImmGetCandidateListA(himc, dwIndex, 0, 0);
    if (dwBufLen)
    {
        LPCANDIDATELIST pCandList = (LPCANDIDATELIST)ImeUiCallback_Malloc(dwBufLen);
        if (pCandList)
        {
            dwBufLen = ImmGetCandidateListA(himc, dwIndex, pCandList, dwBufLen);
            if (dwBufLen)
            {
                int i;
                unsigned long dwWideBufLen = 0;
                for (i = 0; i < (int)pCandList->dwCount; i++)
                    dwWideBufLen += MultiByteToWideChar(g_uCodePage, 0, (char*)pCandList + pCandList->dwOffset[i], -1, 0, 0) * sizeof(unsigned short);
                dwWideBufLen += pCandList->dwOffset[0];
                *ppCandList = (LPCANDIDATELIST)ImeUiCallback_Malloc(dwWideBufLen);
                LPCANDIDATELIST pCandListW = *ppCandList;
                memcpy(pCandListW, pCandList, pCandList->dwOffset[0]);
                unsigned short* pwz = (unsigned short*)((char*)pCandListW + pCandList->dwOffset[0]);
                for (i = 0; i < (int)pCandList->dwCount; i++)
                {
                    pCandListW->dwOffset[i] = (char*)pwz - (char*)pCandListW;
                    pwz += MultiByteToWideChar(g_uCodePage, 0, (char*)pCandList + pCandList->dwOffset[i], -1, pwz, 256);
                }
                dwBufLen = dwWideBufLen;
            }
            ImeUiCallback_Free(pCandList);
        }
    }
    return dwBufLen;
}

// 0x00CB2440
long __stdcall WA_ImmGetCompositionString(HIMC himc, unsigned long dwIndex, void* lpBuf, unsigned long dwBufLen)
{
    char pszMb[256 * 2];
    unsigned long dwRet = ImmGetCompositionStringA(himc, dwIndex, pszMb, sizeof(pszMb));
    switch (dwIndex) {
    case GCS_RESULTSTR:
    case GCS_COMPSTR:
        if (dwRet) {
            pszMb[dwRet] = 0;
            dwRet = (unsigned long)MultiByteToWideChar(g_uCodePage, 0, pszMb, -1, (unsigned short*)lpBuf, dwBufLen);
            if (dwRet) {
                // Note that ImmGetCompositionString() returns number of bytes and MultiByteToWideChar returns number of characters.
                dwRet = (dwRet - 1) * sizeof(unsigned short);
            }
        }
        break;
    case GCS_CURSORPOS:
        dwRet /= 2;
        break;
    case GCS_COMPATTR: {
        char pszMb2[256 * 2];
        unsigned long dwRet2 = ImmGetCompositionStringA(himc, GCS_COMPSTR, pszMb2, sizeof(pszMb2));
        if (!dwRet2) {
            dwRet2 = ImmGetCompositionStringA(himc, GCS_RESULTSTR, pszMb2, sizeof(pszMb2));
            if (!dwRet2) {
                return 0;
            }
        }
        char* pOut = (char*)lpBuf;
        for (unsigned long i = 0; i < dwRet; i++) {
            *pOut++ = pszMb[i];   // copy attribute
            if (_IsLeadByte(pszMb2[i]))
                i++;
        }
        dwRet = pOut - (char*)lpBuf;
        }
        break;
    }
    return dwRet;
}
#endif

// 0x00CB2590
static void ComposeCandidateLine(TCHAR* pszBuffer,int index,LPCTSTR pszCandidate)
{
 TCHAR* psz=pszBuffer;
 *psz++=(TCHAR)('0'+index%10);
 if(g_bVerticalCand) *psz++=' ';
 while(*pszCandidate) *psz++=*pszCandidate++;
 if(!g_bVerticalCand) *psz++=' ';
 *psz=0;
}

#ifndef FABLE_TEST_IMEUI_PLATFORM
// 0x00CB25F0
void __fastcall SendCompString()
{
    int i, iLen = lstrlenW(g_szCompositionString);
    if (ImeUiCallback_OnChar)
    {
        const unsigned short* pwz = g_szCompositionString;
        for (i = 0; i < iLen; i++)
        {
            ImeUiCallback_OnChar(pwz[i]);
        }
        return;
    }
    for (i = 0; i < iLen; i++)
    {
        SendKeyMsg(g_hwndCurr, 0x0102 /* WM_CHAR */, (unsigned int)g_szCompositionString[i]);
    }
}

// 0x00CB2670
unsigned long __fastcall GetCandidateList(HIMC himc, unsigned long dwIndex, tagCANDIDATELIST** ppCandList)
{
    unsigned long dwBufLen = _ImmGetCandidateList(himc, dwIndex, 0, 0);
    if (dwBufLen)
    {
        *ppCandList = (tagCANDIDATELIST*)ImeUiCallback_Malloc(dwBufLen);
        dwBufLen = _ImmGetCandidateList(himc, dwIndex, *ppCandList, dwBufLen);
    }
    return dwBufLen;
}
#endif

// 0x00CB26B0
static void SendControlKeys( UINT vk, UINT num )
{
    if( num == 0 )
        return;
    for( UINT i = 0; i < num; i++ )
    {
        SendKeyMsg_DOWN(g_hwndCurr, vk);
    }
    SendKeyMsg_UP(g_hwndCurr, vk);
}
// 0x00CB2710
static void CancelCompString( HWND hwnd, bool bUseBackSpace = true, int iNewStrLen = 0 )
{
    if( g_dwIMELevel != 3 )
        return;
    int cc = GetCharCount( g_szCompositionString );
    int i;
    
    SendControlKeys( VK_RIGHT, cc - g_IMECursorChars );

    if( bUseBackSpace || g_bInsertMode )
        iNewStrLen = 0;

    if( iNewStrLen < cc )
    {
        for( i = 0; i < cc - iNewStrLen; i++ )
        {
            SendKeyMsg_DOWN(hwnd, VK_BACK);
            SendKeyMsg( hwnd, WM_CHAR, 8 );	
        }
        SendKeyMsg_UP(hwnd, VK_BACK);
    }
    else
        iNewStrLen = cc;

    SendControlKeys( VK_LEFT, iNewStrLen );
}

// 0x00CB27F0
static void InitCompStringData()
{
    g_IMECursorBytes = 0;
    g_IMECursorChars = 0;
    memset( &g_szCompositionString, 0, sizeof( g_szCompositionString ) );
    memset( &g_szCompAttrString, 0, sizeof( g_szCompAttrString ) );
}

// 0x00CB2820
static void DrawCaret(DWORD x,DWORD y,DWORD height)
{
 if(g_bCaretDraw) ImeUiCallback_DrawRect(x,y+gSkinIME.caretYMargin,x+gSkinIME.caretWidth,
 y+height-gSkinIME.caretYMargin,g_CaretInfo.colorComp);
}

#ifndef FABLE_TEST_IMEUI_PLATFORM
// 0x00CB2860
void __fastcall ImeUi_SetCaretPosition(unsigned int x, unsigned int y)
{
    if (!g_bInitialized)
        return;
    g_CaretInfo.caretX = x;
    g_CaretInfo.caretY = y;
}

// 0x00CB2880
void __fastcall ImeUi_SetCompStringAppearance(CImeUiFont_Base* pFont, unsigned long color, const RECT* prc)
{
    if (!g_bInitialized)
        return;
    g_CaretInfo.pFont = pFont;
    g_CaretInfo.margins = *prc;

    if (0 == gSkinIME.candColorText)
        g_CaretInfo.colorCand = color;
    else
        g_CaretInfo.colorCand = gSkinIME.candColorText;
    if (0 == gSkinIME.compColorText)
        g_CaretInfo.colorComp = color;
    else
        g_CaretInfo.colorComp = gSkinIME.compColorText;
}

// 0x00CB28E0
bool __fastcall ImeUi_IsEnabled()
{
    return g_bImeEnabled;
}

// 0x00CB28F0
DWORD __stdcall GetImeId(UINT uIndex)
{
    static HKL hklPrev = 0;
    static DWORD dwRet[2] = { 0, 0 };

    DWORD dwVerSize;
    DWORD dwVerHandle;
    LPVOID lpVerBuffer;
    LPVOID lpVerData;
    UINT cbVerData;
    char szTmp[1024];

    if (uIndex >= sizeof(dwRet) / sizeof(dwRet[0]))
        return 0;

    if (hklPrev == g_hklCurrent)
        return dwRet[uIndex];

    hklPrev = g_hklCurrent;  // Save for the next invocation
    DWORD dwLang = (DWORD)g_hklCurrent & 0xffff;

    // Check if we are using an older Chinese IME; check if the system is NT; IME that doesn't implement Reading String API
    if ((g_hklCurrent == _CHT_HKL || g_hklCurrent == _CHT_HKL2 || g_hklCurrent == _CHS_HKL) &&
        ImmGetIMEFileNameA(g_hklCurrent, szTmp, (sizeof(szTmp) / sizeof(szTmp[0])) - 1) > 0 &&
        (_GetReadingString ||
         CompareStringA(MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), SORT_DEFAULT), NORM_IGNORECASE, szTmp, -1, _CHT_IMEFILENAME1, -1) == CSTR_EQUAL ||
         CompareStringA(MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), SORT_DEFAULT), NORM_IGNORECASE, szTmp, -1, _CHT_IMEFILENAME2, -1) == CSTR_EQUAL ||
         CompareStringA(MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), SORT_DEFAULT), NORM_IGNORECASE, szTmp, -1, _CHT_IMEFILENAME3, -1) == CSTR_EQUAL ||
         CompareStringA(MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), SORT_DEFAULT), NORM_IGNORECASE, szTmp, -1, _CHS_IMEFILENAME1, -1) == CSTR_EQUAL ||
         CompareStringA(MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), SORT_DEFAULT), NORM_IGNORECASE, szTmp, -1, _CHS_IMEFILENAME2, -1) == CSTR_EQUAL))
    {
        dwVerSize = GetFileVersionInfoSizeA(szTmp, &dwVerHandle);
        if (dwVerSize)
        {
            lpVerBuffer = ImeUiCallback_Malloc(dwVerSize);
            if (lpVerBuffer &&
                GetFileVersionInfoA(szTmp, dwVerHandle, dwVerSize, lpVerBuffer) &&
                VerQueryValueA(lpVerBuffer, "\\", &lpVerData, &cbVerData))
            {
                DWORD dwVer = ((VS_FIXEDFILEINFO*)lpVerData)->dwFileVersionMS;
                dwVer = (dwVer & 0x00ff0000) << 8 | (dwVer & 0x000000ff) << 16;
                if (_GetReadingString ||
                    dwLang == LANG_CHT &&
                    (dwVer == MAKEIMEVERSION(4, 2) ||
                     dwVer == MAKEIMEVERSION(4, 3) ||
                     dwVer == MAKEIMEVERSION(4, 4) ||
                     dwVer == MAKEIMEVERSION(5, 0) ||
                     dwVer == MAKEIMEVERSION(5, 1) ||
                     dwVer == MAKEIMEVERSION(5, 2) ||
                     dwVer == MAKEIMEVERSION(6, 0)) ||
                    dwLang == LANG_CHS &&
                    (dwVer == MAKEIMEVERSION(4, 1) ||
                     dwVer == MAKEIMEVERSION(4, 2) ||
                     dwVer == MAKEIMEVERSION(5, 3)))
                {
                    dwRet[0] = dwVer | dwLang;
                    dwRet[1] = ((VS_FIXEDFILEINFO*)lpVerData)->dwFileVersionLS;
                    ImeUiCallback_Free(lpVerBuffer);
                    return dwRet[0];
                }
            }
            ImeUiCallback_Free(lpVerBuffer);   // retail frees a null buffer too (Malloc failure reaches the Free)
        }
    }
    dwRet[0] = dwRet[1] = 0;
    return dwRet[uIndex];
}


// 0x00CB2B90
bool __fastcall ImeUi_IgnoreHotKey(const MSG* pmsg)
{
    if (!g_bInitialized || !pmsg)
        return false;

    if (pmsg->wParam == 0xE5 /* VK_PROCESSKEY */ &&
        (pmsg->message == 0x0100 /* WM_KEYDOWN */ || pmsg->message == 0x0104 /* WM_SYSKEYDOWN */))
    {
        bool bCtrl, bShift, bAlt;
        unsigned int uVkReal = ImmGetVirtualKey(pmsg->hwnd);
        // special case #1 - VK_JUNJA toggles half/full width input mode in Korean IME.
        if (uVkReal == 0x17 /* VK_JUNJA */)
        {
            return true;
        }
        // special case #2 - disable right arrow key that switches the candidate list to expanded mode in CHT IME.
        if (uVkReal == 0x27 /* VK_RIGHT */ && g_bCandList && GETLANG() == LANG_CHT)
        {
            return true;
        }
        bCtrl = (GetKeyState(0x11 /* VK_CONTROL */) & 0x8000) ? true : false;
        bShift = (GetKeyState(0x10 /* VK_SHIFT */) & 0x8000) ? true : false;
        bAlt = (GetKeyState(0x12 /* VK_MENU */) & 0x8000) ? true : false;
        for (int i = 0; i < COUNTOF(aHotKeys); i++)
        {
            if (aHotKeys[i].m_bCtrl == bCtrl &&
                aHotKeys[i].m_bShift == bShift &&
                aHotKeys[i].m_bAlt == bAlt &&
                aHotKeys[i].m_uVk == uVkReal)
                return true;
        }
    }
    return false;
}

// 0x00CB2C60
void __fastcall ImeUi_FinalizeString(bool bSend)
{
    HIMC himc;
    if (!g_bInitialized || g_bFinalizeProcessing || 0 == (himc = ImmGetContext(g_hwndCurr)))
        return;
    g_bFinalizeProcessing = true;

    if (g_dwIMELevel == 2 && bSend)
    {
        // Send composition string to app.
        long lRet = lstrlenW(g_szCompositionString);
        (void)lRet;
        _SendCompString();
    }

    InitCompStringData();
    // clear composition string in IME
    ImmNotifyIME(himc, 0x15 /* NI_COMPOSITIONSTR */, 4 /* CPS_CANCEL */, 0);
    // the following line is necessary as Korean IME doesn't close cand list when comp string is cancelled.
    ImmNotifyIME(himc, 0x11 /* NI_CLOSECANDIDATE */, 0, 0);
    ImmReleaseContext(g_hwndCurr, himc);
    g_bFinalizeProcessing = false;
}

// 0x00CB2D20
void __fastcall SetCompStringColor()
{
    // change color setting according to current IME level.
    unsigned long dwTranslucency = (g_dwIMELevel == 2) ? 0xff000000 : ((unsigned long)gSkinIME.compTranslucence << 24);
    gSkinCompStr.colorInput = dwTranslucency | gSkinIME.compColorInput;
    gSkinCompStr.colorTargetConv = dwTranslucency | gSkinIME.compColorTargetConv;
    gSkinCompStr.colorConverted = dwTranslucency | gSkinIME.compColorConverted;
    gSkinCompStr.colorTargetNotConv = dwTranslucency | gSkinIME.compColorTargetNotConv;
    gSkinCompStr.colorInputErr = dwTranslucency | gSkinIME.compColorInputErr;
}
#endif

// 0x00CB2D90
static void SetSupportLevel(DWORD dwImeLevel)
{
 if(dwImeLevel<2 || 3<dwImeLevel) return;
 if(GETPRIMLANG()==LANG_KOREAN) dwImeLevel=3;
 g_dwIMELevel=dwImeLevel;
 ImeUi_FinalizeString(false);
 SetCompStringColor();
}

void __fastcall ImeUi_SetSupportLevel(unsigned long dwImeLevel)   // 0x00CB2DD0
{
    if (!g_bInitialized)
        return;
    g_dwIMELevelSaved = dwImeLevel;
    SetSupportLevel(dwImeLevel);
}

#ifndef FABLE_TEST_IMEUI_PLATFORM
// 0x00CB2E20
void __fastcall ImeUi_SetAppearance(const IMEUI_APPEARANCE* pia)
{
    if (!g_bInitialized || !pia)
        return;
    gSkinIME = *pia;
    gSkinIME.symbolColor &= 0xffffff;               // mask translucency
    gSkinIME.symbolColorOff &= 0xffffff;            // mask translucency
    gSkinIME.symbolColorText &= 0xffffff;           // mask translucency
    gSkinIME.compColorInput &= 0xffffff;            // mask translucency
    gSkinIME.compColorTargetConv &= 0xffffff;       // mask translucency
    gSkinIME.compColorConverted &= 0xffffff;        // mask translucency
    gSkinIME.compColorTargetNotConv &= 0xffffff;    // mask translucency
    gSkinIME.compColorInputErr &= 0xffffff;         // mask translucency
    SetCompStringColor();
}

// 0x00CB2EC0
bool __fastcall ImeUi_GetCaretStatus()
{
    return !g_bInitialized || !g_szCompositionString[0];
}

// 0x00CB2EE0
void __fastcall ImeUi_SetScreenDimension(unsigned int width, unsigned int height)
{
    if (!g_bInitialized)
        return;
    g_screenWidth = width;
    g_screenHeight = height;
}

// 0x00CB2F00
void __fastcall _PumpMessage()
{
    MSG msg;
    while (PeekMessageA(&msg, 0, 0, 0, 0 /* PM_NOREMOVE */))
    {
        if (!GetMessageA(&msg, 0, 0, 0))
        {
            PostQuitMessage(msg.wParam);
            return;
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}

// 0x00CB2F80
static void DrawImeIndicator()
{
    bool bOn = g_dwState != IMEUI_STATE_OFF;

    IMEUI_VERTEX PieData[16];
    float SizeOfPie = ( float )gSkinIME.symbolHeight;

    memset( PieData, 0, sizeof( PieData ) );

    switch( gSkinIME.symbolPlacement )
    {
        case 0: // vertical centering IME indicator
        {
            if( SizeOfPie + g_CaretInfo.margins.right + 4 > g_screenWidth )
            {
                PieData[0].sx = ( -SizeOfPie / 2 ) + g_CaretInfo.margins.left - 4;
                PieData[0].sy = (float)g_CaretInfo.margins.bottom - gSkinIME.symbolHeight/2;
            }
            else
            {
                PieData[0].sx = -( SizeOfPie / 2 ) + g_CaretInfo.margins.right + gSkinIME.symbolHeight + 4;
                PieData[0].sy = (float)g_CaretInfo.margins.bottom - gSkinIME.symbolHeight/2;
            }
            break;
        }
        case 1: // upperleft
            PieData[0].sx = 4 + ( SizeOfPie / 2 );
            PieData[0].sy = 4 + ( SizeOfPie / 2 );
            break;
        case 2: // upperright
            PieData[0].sx = g_screenWidth - ( 4 + ( SizeOfPie / 2 ) );
            PieData[0].sy = 4 + ( SizeOfPie / 2 );
            break;
        case 3: // lowerright
            PieData[0].sx = g_screenWidth - ( 4 + ( SizeOfPie / 2 ) );
            PieData[0].sy = g_screenHeight - ( 4 + ( SizeOfPie / 2 ) );
            break;
        case 4: // lowerleft
            PieData[0].sx = 4 + ( SizeOfPie / 2 );
            PieData[0].sy = g_screenHeight - ( 4 + ( SizeOfPie / 2 ) );
            break;
    }
    PieData[0].rhw = 1.0f;
    if( bOn )
    {
        if( GetTickCount() - lastSwirl > 250 )
        {
            swirl++;
            lastSwirl = GetTickCount();
            if( swirl > 13 )
                swirl = 0;
        }
    }
    else
        swirl = 0;
    for( int t1 = 1; t1 < 16; t1++ )
    {
        float radian = 2.0f * 3.1415926f * ( t1 - 1 + ( DWORD(bOn) * swirl ) ) / 14.0f;
        PieData[t1].sx = ( float )( PieData[0].sx + (float)cos( radian ) * SizeOfPie / 2.0f );
        PieData[t1].sy = ( float )( PieData[0].sy + (float)sin( radian ) * SizeOfPie / 2.0f );
        PieData[t1].rhw = 1.0f;
    }

    PieData[0].color = 0xffffff + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
    if( !gSkinIME.symbolColor && bOn )
    {
        {
            PieData[1].color = 0xff0000 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[2].color = 0xff3000 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[3].color = 0xff6000 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[4].color = 0xff9000 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[5].color = 0xffC000 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[6].color = 0xffff00 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[7].color = 0xC0ff00 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[8].color = 0x90ff00 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[9].color = 0x60ff00 + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[10].color = 0x30c0ff + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[11].color = 0x00a0ff + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[12].color = 0x3090ff + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[13].color = 0x6060ff + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[14].color = 0x9030ff + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
            PieData[15].color = 0xc000ff + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
        }
    }
    else
    {
        DWORD dwColor = bOn ? gSkinIME.symbolColor : gSkinIME.symbolColorOff;
        for( int t1 = 1; t1 < 16; t1++ )
        {
            PieData[t1].color = dwColor + ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 );
        }
    }

    ImeUiCallback_DrawFans( PieData, 16 );

    float fHeight = gSkinIME.symbolHeight * 0.625f;

    // fix for Ent Gen #120 - reduce the height of character when Korean IME is on
    if( GETPRIMLANG() == LANG_KOREAN && bOn )
    {
        fHeight *= 0.8f;
    }

    if( gSkinIME.symbolFont )
    {

        // GOS deals height in points that is 1/72nd inch and assumes display device is 96dpi.
        fHeight = fHeight * (96.0f / 72.0f);
        gSkinIME.symbolFont->SetHeight( ( UINT )fHeight );
        gSkinIME.symbolFont->SetColor( ( ( ( DWORD )gSkinIME.symbolTranslucence ) << 24 ) | gSkinIME.symbolColorText );

        //
        // draw the proper symbol over the fan
        //
        DWORD w, h;
        LPCTSTR cszSymbol = ( g_dwState == IMEUI_STATE_ON ) ? g_pszIndicatior : g_aszIndicator[0];

        gSkinIME.symbolFont->GetTextExtent( cszSymbol, &w, &h );
        gSkinIME.symbolFont->SetPosition( ( int )( PieData[0].sx ) - w / 2, ( int )( PieData[0].sy ) - h / 2 );
        gSkinIME.symbolFont->DrawText( cszSymbol );

    }
}

// 0x00CB3420
static void __stdcall GetReadingWindowOrientation(DWORD dwId)
{
    g_bHorizontalReading = (g_hklCurrent == _CHS_HKL) || (g_hklCurrent == _CHT_HKL_NEW_CHANG_JIE) || (dwId == 0);
    if (!g_bHorizontalReading && IMEID_LANG(dwId) == LANG_CHT)
    {
        char szRegPath[MAX_PATH];
        HKEY hkey;
        DWORD dwVer = IMEID_VER(dwId);
        lstrcpyA(szRegPath, "software\\microsoft\\windows\\currentversion\\");
        lstrcatA(szRegPath, (dwVer >= MAKEIMEVERSION(5, 1)) ? "MSTCIPH" : "TINTLGNT");
        LONG lRc = RegOpenKeyExA(HKEY_CURRENT_USER, szRegPath, 0, KEY_READ, &hkey);
        if (lRc == ERROR_SUCCESS)
        {
            DWORD dwSize = sizeof(DWORD), dwMapping, dwType;
            lRc = RegQueryValueExA(hkey, "keyboard mapping", 0, &dwType, (BYTE*)&dwMapping, &dwSize);
            if (lRc == ERROR_SUCCESS)
            {
                if (
                    (dwVer <= MAKEIMEVERSION(5, 0) &&
                     ((BYTE)dwMapping == 0x22 || (BYTE)dwMapping == 0x23)) ||
                    ((dwVer == MAKEIMEVERSION(5, 1) || dwVer == MAKEIMEVERSION(5, 2)) &&
                     (BYTE)dwMapping >= 0x22 && (BYTE)dwMapping <= 0x24)
                   )
                {
                    g_bHorizontalReading = true;
                }
            }
            RegCloseKey(hkey);
        }
    }
}

// 0x00CB3570
void __fastcall ImeUi_ToggleLanguageBar(BOOL bRestore)
{
    static BOOL prevRestore = TRUE;
    bool bCheck = ( prevRestore == TRUE || bRestore == TRUE );
    prevRestore = bRestore;
    if ( !bCheck )
        return;

    static int iShowStatusWindow = -1;
    if ( iShowStatusWindow == -1 )
    {
        iShowStatusWindow = IsNT() && g_osi.dwMajorVersion >= 5 &&
            ( g_osi.dwMinorVersion > 1 || ( g_osi.dwMinorVersion == 1 && lstrlenA( g_osi.szCSDVersion ) ) ) ? 1 : 0;
    }
    HWND hwndImeDef = ImmGetDefaultIMEWnd(g_hwndCurr);
    if ( hwndImeDef && bRestore && iShowStatusWindow )
        SendMessageA(hwndImeDef, WM_IME_CONTROL, IMC_OPENSTATUSWINDOW, 0);
    HRESULT hr;
    hr = CoInitialize(NULL);
    if (SUCCEEDED(hr))
    {
        ITfLangBarMgr* plbm = NULL;
        hr = CoCreateInstance(CLSID_TF_LangBarMgr, NULL, CLSCTX_INPROC_SERVER, IID_ITfLangBarMgr, (void**)&plbm);
        if (SUCCEEDED(hr) && plbm)
        {
            DWORD dwCur;
            ULONG uRc;
            if (SUCCEEDED(hr))
            {
                if (bRestore)
                {
                    if (g_dwPrevFloat)
                        hr = plbm->ShowFloating(g_dwPrevFloat);
                }
                else
                {
                    hr = plbm->GetShowFloatingStatus(&dwCur);
                    if (SUCCEEDED(hr))
                        g_dwPrevFloat = dwCur;
                    if ( !( g_dwPrevFloat & TF_SFT_DESKBAND ) )
                    {
                        hr = plbm->ShowFloating(TF_SFT_HIDDEN);
                    }
                }
            }
            uRc = plbm->Release();
        }
        CoUninitialize();
    }

    if ( hwndImeDef && !bRestore )
    {
        // The following OPENSTATUSWINDOW is required to hide ATOK16 toolbar (FS9:#7546)
        SendMessageA(hwndImeDef, WM_IME_CONTROL, IMC_OPENSTATUSWINDOW, 0);
        SendMessageA(hwndImeDef, WM_IME_CONTROL, IMC_CLOSESTATUSWINDOW, 0);
    }
}

// 0x00CB36E0
void __fastcall SetImeApi()
{
    _GetReadingString = 0;
    _ShowReadingWindow = 0;

    char szImeFile[260 /* MAX_PATH */ + 1];
    HKL kl = g_hklCurrent;
    if (ImmGetIMEFileNameA(kl, szImeFile, sizeof(szImeFile) / sizeof(szImeFile[0]) - 1) <= 0)
        return;
    HMODULE hIme = LoadLibraryA(szImeFile);
    if (!hIme)
        return;
    _GetReadingString = (unsigned int (__stdcall*)(HIMC, unsigned int, unsigned short*, int*, int*, unsigned int*))
        (GetProcAddress(hIme, "GetReadingString"));
    _ShowReadingWindow = (int (__stdcall*)(HIMC himc, int))
        (GetProcAddress(hIme, "ShowReadingWindow"));

    if (_ShowReadingWindow)
    {
        HIMC himc;
        if (0 != (himc = ImmGetContext(g_hwndCurr)))
        {
            _ShowReadingWindow(himc, false);
            ImmReleaseContext(g_hwndCurr, himc);
        }
    }
}

// 0x00CB37A0
void __fastcall CheckInputLocale()
{
    static HKL hklPrev = 0;
    g_hklCurrent = GetKeyboardLayout(0);
    if (hklPrev == g_hklCurrent)
    {
        return;
    }
    hklPrev = g_hklCurrent;
    switch (GETPRIMLANG())
    {
    // Simplified Chinese
    case LANG_CHINESE:
        g_bVerticalCand = true;
        switch (GETSUBLANG())
        {
        case SUBLANG_CHINESE_SIMPLIFIED:
            g_pszIndicatior = g_aszIndicator[INDICATOR_CHS];
            g_bVerticalCand = GetImeId() == 0;
            break;
        case SUBLANG_CHINESE_TRADITIONAL:
            g_pszIndicatior = g_aszIndicator[INDICATOR_CHT];
            break;
        default:    // unsupported sub-language
            g_pszIndicatior = g_aszIndicator[INDICATOR_NON_IME];
            break;
        }
        break;
    // Korean
    case LANG_KOREAN:
        g_pszIndicatior = g_aszIndicator[INDICATOR_KOREAN];
        g_bVerticalCand = false;
        break;
    // Japanese
    case LANG_JAPANESE:
        g_pszIndicatior = g_aszIndicator[INDICATOR_JAPANESE];
        g_bVerticalCand = true;
        break;
    default:
        g_pszIndicatior = g_aszIndicator[INDICATOR_NON_IME];
    }
    char szCodePage[8];
    int iRc = GetLocaleInfoA(MAKELCID(GETLANG(), SORT_DEFAULT), LOCALE_IDEFAULTANSICODEPAGE, szCodePage, COUNTOF(szCodePage)); iRc;
    g_uCodePage = _strtoul(szCodePage, 0, 16);
    for (int i = 0; i < 256; i++)
    {
        LeadByteTable[i] = (unsigned char)IsDBCSLeadByteEx(g_uCodePage, (unsigned char)i);
    }
}
#else
void __fastcall DrawImeIndicator();
#endif

// 0x00CB38E0
void __fastcall ImeUi_RenderUI(bool bDrawCompAttr,bool bDrawOtherUi)
{
 if(!g_bInitialized || !g_bImeEnabled || !g_CaretInfo.pFont) return;
 if(!bDrawCompAttr && !bDrawOtherUi) return;
 if(g_dwIMELevel==2) {if(!bDrawOtherUi) return;}
 if(bDrawOtherUi) DrawImeIndicator();

    UINT uCurrentTime = GetTickCount();
    if( uCurrentTime - g_uCaretBlinkLast > g_uCaretBlinkTime )
    {
        g_uCaretBlinkLast = uCurrentTime;
        g_bCaretDraw = !g_bCaretDraw;
    }

    int i = 0;

    g_CaretInfo.pFont->SetColor( g_CaretInfo.colorComp );

    DWORD uDummy;

    int len = (int)lstrlenW( g_szCompositionString );

    DWORD bgX = g_CaretInfo.caretX;
    DWORD bgY = g_CaretInfo.caretY;
    DWORD candX = POSITION_UNINITIALIZED;
    DWORD candY = 0;
    LPTSTR pszMlcs = g_szMultiLineCompString;

    DWORD wCompChar = 0;
    DWORD hCompChar;
    g_CaretInfo.pFont->GetTextExtent( TEXT( " " ), &uDummy, &hCompChar );
    if( g_dwIMELevel == 3 && g_IMECursorBytes && g_szCompositionString[0] )
    {
        
        TCHAR temp = g_szCompositionString[g_IMECursorBytes];
        g_szCompositionString[g_IMECursorBytes] = 0;
        g_CaretInfo.pFont->GetTextExtent( g_szCompositionString, &wCompChar, &hCompChar );
        g_szCompositionString[g_IMECursorBytes] = temp;
        bgX -= wCompChar;
    }

    bool saveCandPos = false;
    DWORD cType = 1;
    LPTSTR pszCurrentCompLine = g_szCompositionString;
    DWORD dwCompLineStart = bgX;
    DWORD bgXnext = bgX;

    if( GETPRIMLANG() != LANG_KOREAN || g_bCaretDraw )	
        for( i = 0; i < len; i += cType )
        {
            DWORD bgColor = 0x00000000;
            TCHAR szChar[3];
            szChar[0] = g_szCompositionString[i];
            szChar[1] = szChar[2] = 0;
            bgX = bgXnext;
            TCHAR cSave = g_szCompositionString[i + cType];
            g_szCompositionString[i + cType] = 0;
            g_CaretInfo.pFont->GetTextExtent( pszCurrentCompLine, &bgXnext, &hCompChar );
            g_szCompositionString[i + cType] = cSave;
            bgXnext += dwCompLineStart;
            wCompChar = bgXnext - bgX;

            switch( g_szCompAttrString[i] )
            {
                case ATTR_INPUT:
                    bgColor = gSkinCompStr.colorInput;
                    break;
                case ATTR_TARGET_CONVERTED:
                    bgColor = gSkinCompStr.colorTargetConv;
                    if( IMEID_LANG( GetImeId() ) != LANG_CHS )
                        saveCandPos = true;
                    break;
                case ATTR_CONVERTED:
                    bgColor = gSkinCompStr.colorConverted;
                    break;
                case ATTR_TARGET_NOTCONVERTED:

                    bgColor = gSkinCompStr.colorTargetNotConv;
                    break;
                case ATTR_INPUT_ERROR:
                    bgColor = gSkinCompStr.colorInputErr;
                    break;
                default:
                    
                    break;
            }

            if( g_dwIMELevel == 3 )
            {
                if( bDrawCompAttr && ( LONG )bgX >= g_CaretInfo.margins.left && ( LONG )bgX <= g_CaretInfo.margins.right )
                {
                    ImeUiCallback_DrawRect(bgX,bgY,bgX+wCompChar,bgY+hCompChar,bgColor);
                }
            }
            else if( g_dwIMELevel == 2 )
            {

                bool bWrite = (pszMlcs - g_szMultiLineCompString <
                    (unsigned int)(COUNTOF(g_szMultiLineCompString) - 5 * (3 - sizeof(TCHAR))));

                if( ( LONG )( bgX + wCompChar ) >= g_CaretInfo.margins.right )
                {
                    bgX = dwCompLineStart = bgXnext = g_CaretInfo.margins.left;
                    bgY = bgY + hCompChar;
                    pszCurrentCompLine = g_szCompositionString + i;
                    if( bWrite )
                    {
                        if( pszMlcs == g_szMultiLineCompString || pszMlcs[-1] == 0 ) 
                            *pszMlcs++ = ' ';	
                        *pszMlcs++ = 0;
                    }
                }
                    ImeUiCallback_DrawRect( bgX, bgY, bgX + wCompChar, bgY + hCompChar, bgColor );
                if( bWrite )
                {
                    *pszMlcs++ = g_szCompositionString[i];
                }
                if( ( DWORD )i == g_IMECursorBytes )
                {
                    DrawCaret(bgX,bgY,hCompChar);
                }
            }
            if( ( saveCandPos && candX == POSITION_UNINITIALIZED ) ||
                ( IMEID_LANG( GetImeId() ) == LANG_CHS && (int)(i / ( 3 - sizeof( TCHAR ) )) == ( int )g_IMECursorChars ) )
            {
                candX = bgX;
                candY = bgY;
            }
            saveCandPos = false;
        }

    bgX = bgXnext;
    if( g_dwIMELevel == 2 )
    {
        
        if( len != 0 && ( DWORD )i == g_IMECursorBytes )
        {
            DrawCaret(bgX,bgY,hCompChar);
        }

        *pszMlcs++ = 0;
        *pszMlcs++ = 0;
        DWORD x, y;
        x = g_CaretInfo.caretX;
        y = g_CaretInfo.caretY;
        pszMlcs = g_szMultiLineCompString;
        while (*pszMlcs &&
            pszMlcs - g_szMultiLineCompString < (unsigned int)(COUNTOF(g_szMultiLineCompString)))
        {
            g_CaretInfo.pFont->SetPosition(x, y);
            g_CaretInfo.pFont->DrawText(pszMlcs);
            pszMlcs += lstrlenW(pszMlcs) + 1;
            x = g_CaretInfo.margins.left;
            y += hCompChar;
        }
    }

 if(!bDrawOtherUi) return;
 {
    
    if( !g_dwCount || g_szCandidate[0][0] == 0 )
    {
        return;
    }

    if(candX==0) {candX=g_CaretInfo.caretX;candY=g_CaretInfo.caretY;}

    SIZE largest;
    largest.cx = largest.cy = 0;

    DWORD uDigitWidth;
    DWORD uSpaceWidth;
    g_CaretInfo.pFont->GetTextExtent(TEXT("0"),&uDigitWidth,(DWORD*)&largest.cy);
    g_CaretInfo.pFont->GetTextExtent(TEXT(" "),&uSpaceWidth,(DWORD*)&largest.cy);
    DWORD dwMarginX = ( uSpaceWidth + 1 ) / 2;
    DWORD adwCandWidth[ MAX_CANDLIST ];

    DWORD dwCandWidth = 0;
    if( g_bReadingWindow && g_bHorizontalReading )
        g_CaretInfo.pFont->GetTextExtent( g_szReadingString, ( DWORD* )&largest.cx, ( DWORD* )&largest.cy );
    else
    {
        for( int i = 0; g_szCandidate[i][0] && i < g_uCandPageSize; i++ )
        {
            DWORD tx,ty;
            g_CaretInfo.pFont->GetTextExtent(g_szCandidate[i],&tx,&ty);

            if( ( signed )tx > largest.cx )
                largest.cx = tx;
            if( ( signed )ty > largest.cy )
                largest.cy = ty;
            adwCandWidth[ i ] = tx;
            dwCandWidth += tx;
        }
    }

    DWORD slotsUsed;
    if( g_bReadingWindow && g_dwCount < g_uCandPageSize )
        slotsUsed = g_dwCount;
    else
        slotsUsed = g_uCandPageSize;

    DWORD dwCandHeight;
    if( g_bVerticalCand && !( g_bReadingWindow && g_bHorizontalReading ) )
        dwCandHeight = slotsUsed * largest.cy + 2;
    else
        dwCandHeight = largest.cy + 2;
    if( candY + hCompChar + dwCandHeight > g_screenHeight )
        candY -= dwCandHeight;
    else
        candY += hCompChar;
    if( ( int )candY < 0 )
        candY = 0;

    if( !g_bReadingWindow && IMEID_LANG( GetImeId() ) == LANG_CHS )
        dwCandWidth += dwMarginX * ( slotsUsed );
    else if( g_bReadingWindow && g_bHorizontalReading )
        dwCandWidth = largest.cx + 2 + dwMarginX * 2;
    else if( g_bVerticalCand || g_bReadingWindow )
        dwCandWidth = largest.cx + 2 + dwMarginX * 2;
    else
        dwCandWidth = slotsUsed * ( largest.cx + 1 ) + 1;
    if( candX + dwCandWidth > g_screenWidth )
        candX = g_screenWidth - dwCandWidth;
    if( ( int )candX < 0 )
        candX = 0;

    int saveRight;
    int left = candX;
    int top = candY;
    int right = candX + dwCandWidth;
    int bottom = candY + dwCandHeight;
    ImeUiCallback_DrawRect( left, top, right, bottom, gSkinIME.candColorBorder );
    left++;
    top++;
    right--;
    bottom--;
    if( g_bReadingWindow || IMEID_LANG( GetImeId() ) == LANG_CHS )
    {
        ImeUiCallback_DrawRect( left, top, right, bottom, gSkinIME.candColorBase );
    }
    else if( g_bVerticalCand )
    {
        saveRight=right;
        if( !g_bReadingWindow )
        {
            right=left+dwMarginX+uDigitWidth+uSpaceWidth/2-1;
            ImeUiCallback_DrawRect(left,top,right,bottom,gSkinIME.candColorBase);
            left=right+1;
            right=saveRight;
            ImeUiCallback_DrawRect(left,top,right,bottom,gSkinIME.candColorBase);
        }
    }
    else
    {
        for( i = 0; ( DWORD )i < slotsUsed; i++ )
        {
            ImeUiCallback_DrawRect( left, top, left + largest.cx, bottom, gSkinIME.candColorBase );
            left += largest.cx + 1;
        }
    }

    candX++;
    candY++;
    if( g_bReadingWindow && g_bHorizontalReading )
    {
        int iStart = -1, iEnd = -1, iDummy;
        candX += dwMarginX;

        TCHAR szTemp[COUNTOF( g_szReadingString ) ];
        if( g_iReadingError >= 0 )
        {
            lstrcpyW(szTemp,g_szReadingString);
            LPTSTR psz = szTemp + g_iReadingError;
            psz++;
            *psz = 0;
            g_CaretInfo.pFont->GetTextExtent( szTemp, ( DWORD* )&iEnd, ( DWORD* )&iDummy );
            TCHAR cSave = szTemp[ g_iReadingError ];
            szTemp[g_iReadingError] = 0;
            g_CaretInfo.pFont->GetTextExtent( szTemp, ( DWORD* )&iStart, ( DWORD* )&iDummy );
            szTemp[g_iReadingError] = cSave;
            ImeUiCallback_DrawRect( candX + iStart, candY, candX + iEnd, candY + largest.cy,
                                        gSkinIME.candColorBorder );
        }

        g_CaretInfo.pFont->SetPosition( candX, candY );
        g_CaretInfo.pFont->SetColor( g_CaretInfo.colorCand );
        g_CaretInfo.pFont->DrawText( g_szReadingString );

        if( iStart >= 0 )
        {
            g_CaretInfo.pFont->SetPosition( candX + iStart, candY );
                g_CaretInfo.pFont->SetColor( 0xff000000 + ( ~( ( 0x00ffffff ) & g_CaretInfo.colorCand ) ) );
            g_CaretInfo.pFont->DrawText( szTemp + g_iReadingError );
        }
    }
    else
    {
        for( i = 0; i < ( int )g_uCandPageSize && ( DWORD )i < g_dwCount; i++ )
        {
            if( g_dwSelection == ( DWORD )i )
            {
                    g_CaretInfo.pFont->SetColor( 0xff000000 + ( ~( ( 0x00ffffff ) & g_CaretInfo.colorCand ) ) );

                {
                    if( g_bReadingWindow || g_bVerticalCand )
                        ImeUiCallback_DrawRect( candX, candY + i * largest.cy,
                                                candX - 1 + dwCandWidth, candY + ( i + 1 ) * largest.cy,
                                                gSkinIME.candColorBorder );
                    else
                        ImeUiCallback_DrawRect( candX, candY,
                                                candX + adwCandWidth[i], candY + largest.cy,
                                                gSkinIME.candColorBorder );
                }
            }
            else
                g_CaretInfo.pFont->SetColor( g_CaretInfo.colorCand );
            if( g_szCandidate[i][0] != 0 )
            {
                if(g_bReadingWindow || g_bVerticalCand)
                    g_CaretInfo.pFont->SetPosition(dwMarginX+candX,candY+i*largest.cy);
                else
                    g_CaretInfo.pFont->SetPosition(uSpaceWidth/2+candX,candY);
                g_CaretInfo.pFont->DrawText(g_szCandidate[i]);
            }
            if( !g_bReadingWindow && !g_bVerticalCand )
            {
                if( IMEID_LANG( GetImeId() ) == LANG_CHS )
                    candX += adwCandWidth[i] + dwMarginX;
                else
                    candX += largest.cx + 1;
            }
        }
    }

 }
}

#ifndef FABLE_TEST_IMEUI_PLATFORM
// 0x00CB4340
void __stdcall GetReadingString(HWND hWnd)
{
    DWORD dwId = GetImeId();
    if( !dwId )
    {
        return;
    }

    HIMC himc;
    himc = _ImmGetContext( hWnd );
    if( !himc )
        return;

    DWORD dwlen = 0;
    DWORD dwerr = 0;
    WCHAR* wstr = 0;
    bool unicode = FALSE;
    LPINPUTCONTEXT2 lpIMC = 0;

    if( _GetReadingString )
    {
        BOOL bVertical;
        UINT uMaxUiLen;
        dwlen = _GetReadingString( himc, 0, 0, ( PINT )&dwerr, &bVertical, &uMaxUiLen );
        if( dwlen )
        {
            __try { wstr=(WCHAR*)_alloca(dwlen); }
            __except(GetExceptionCode()==EXCEPTION_STACK_OVERFLOW ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
                ImmReleaseContext(hWnd,himc);return;
            }
            dwlen = _GetReadingString( himc, dwlen, wstr, ( PINT )&dwerr, &bVertical, &uMaxUiLen );
        }

        g_bHorizontalReading = bVertical == 0;
        unicode = true;
    }
    else //	IMEs that doesn't implement Reading String API
    {
        lpIMC = _ImmLockIMC( himc );

        // *** hacking code from Michael Yang ***

        LPBYTE p = 0;

        switch( dwId )
        {

            case IMEID_CHT_VER42: // New(Phonetic/ChanJie)IME98  : 4.2.x.x // Win98
            case IMEID_CHT_VER43: // New(Phonetic/ChanJie)IME98a : 4.3.x.x // WinMe, Win2k
            case IMEID_CHT_VER44: // New ChanJie IME98b          : 4.4.x.x // WinXP

                p = *( LPBYTE* )( ( LPBYTE )_ImmLockIMCC( lpIMC->hPrivate ) + 24 );
                if( !p ) break;
                dwlen = *( DWORD* )( p + 7 * 4 + 32 * 4 );
                dwerr = *( DWORD* )( p + 8 * 4 + 32 * 4 );
                wstr = ( WCHAR* )( p + 56 );
                unicode = TRUE;
                break;

            case IMEID_CHT_VER50: // 5.0.x.x // WinME

                p = *( LPBYTE* )( ( LPBYTE )_ImmLockIMCC( lpIMC->hPrivate ) + 3 * 4 ); // PCKeyCtrlManager
                if( !p ) break;
                p = *( LPBYTE* )( ( LPBYTE )p + 1 * 4 + 5 * 4 + 4 * 2 ); // = PCReading = &STypingInfo
                if( !p ) break;
                dwlen = *( DWORD* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 + 16 );
                dwerr = *( DWORD* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 + 16 + 1 * 4 );
                wstr = ( WCHAR* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 );
                unicode = FALSE;
                break;

            case IMEID_CHT_VER51: // 5.1.x.x // IME2002(w/OfficeXP)
            case IMEID_CHT_VER52: // 5.2.x.x // (w/whistler)
            case IMEID_CHS_VER53: // 5.3.x.x // SCIME2k or MSPY3 (w/OfficeXP and Whistler)

                p = *( LPBYTE* )( ( LPBYTE )_ImmLockIMCC( lpIMC->hPrivate ) + 4 );   // PCKeyCtrlManager
                if( !p ) break;
                p = *( LPBYTE* )( ( LPBYTE )p + 1 * 4 + 5 * 4 );                       // = PCReading = &STypingInfo
                if( !p ) break;
                dwlen = *( DWORD* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 + 16 * 2 );
                dwerr = *( DWORD* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 + 16 * 2 + 1 * 4 );
                wstr = ( WCHAR* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 );
                unicode = TRUE;
                break;

                // the code tested only with Win 98 SE (MSPY 1.5/ ver 4.1.0.21)
            case IMEID_CHS_VER41:
            {
                int offset;
                offset = ( GetImeId( 1 ) >= 0x00000002 ) ? 8 : 7;

                p = *( LPBYTE* )( ( LPBYTE )_ImmLockIMCC( lpIMC->hPrivate ) + offset * 4 );
                if( !p ) break;
                dwlen = *( DWORD* )( p + 7 * 4 + 16 * 2 * 4 );
                dwerr = *( DWORD* )( p + 8 * 4 + 16 * 2 * 4 );
                dwerr = min(dwerr,dwlen);
                wstr = ( WCHAR* )( p + 6 * 4 + 16 * 2 * 1 );
                unicode = TRUE;
                break;
            }

            case IMEID_CHS_VER42: // 4.2.x.x // SCIME98 or MSPY2 (w/Office2k, Win2k, WinME, etc)
            {
                int nTcharSize = IsNT() ? sizeof( WCHAR ) : sizeof( char );
                p = *( LPBYTE* )( ( LPBYTE )_ImmLockIMCC( lpIMC->hPrivate ) + 1 * 4 + 1 * 4 + 6 * 4 ); // = PCReading = &STypintInfo
                if( !p ) break;
                dwlen = *( DWORD* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 + 16 * nTcharSize );
                dwerr = *( DWORD* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 + 16 * nTcharSize + 1 * 4 );
                wstr = ( WCHAR* )( p + 1 * 4 + ( 16 * 2 + 2 * 4 ) + 5 * 4 );
                unicode = IsNT() ? TRUE : FALSE;
            }
        }	// switch

        g_szCandidate[0][0] = 0;
        g_szCandidate[1][0] = 0;
        g_szCandidate[2][0] = 0;
        g_szCandidate[3][0] = 0;
    }
    g_dwCount = dwlen;
    g_dwSelection = ( DWORD )-1; // do not select any char
    if( unicode )
    {
        int i;
        for( i = 0; ( DWORD )i < dwlen; i++ ) // dwlen > 0, if known IME : yutakah
        {
            if( dwerr <= ( DWORD )i && g_dwSelection == ( DWORD )-1 )
            { // select error char
                g_dwSelection = i;
            }
            g_szCandidate[i][0] = wstr[i];
            g_szCandidate[i][1] = 0;
        }
        g_szCandidate[i][0] = 0;
    }
    else
    {
        char* p = ( char* )wstr;
        int i, j;
        for( i = 0, j = 0; ( DWORD )i < dwlen; i++, j++ ) // dwlen > 0, if known IME : yutakah
        {
            if( dwerr <= ( DWORD )i && g_dwSelection == ( DWORD )-1 )
            {
                g_dwSelection = ( DWORD )j;
            }
            MultiByteToWideChar( g_uCodePage, 0, p + i, 1 + ( _IsLeadByte( p[i] ) ? 1 : 0 ),
                g_szCandidate[j], 1 );
            if ( _IsLeadByte( p[i] ) )
            {
                i++;
            }
        }
        g_szCandidate[j][0] = 0;
        g_dwCount = j;
    }
    if( !_GetReadingString )
    {
        _ImmUnlockIMCC( lpIMC->hPrivate );
        _ImmUnlockIMC( himc );
        GetReadingWindowOrientation( dwId );
    }
    _ImmReleaseContext( hWnd, himc );

    g_bReadingWindow = true;
    if( g_bHorizontalReading )
    {
        g_iReadingError = -1;
        g_szReadingString[0] = 0;
        for( UINT i = 0; i < g_dwCount; i++ )
        {
            if( g_dwSelection == ( DWORD )i )
                g_iReadingError = lstrlenW(g_szReadingString);
            LPCTSTR pszTmp = g_szCandidate[i];
            lstrcatW(g_szReadingString,pszTmp);
        }
    }
    g_uCandPageSize = MAX_CANDLIST;
}

// 0x00CB47C0
void __fastcall CheckToggleState()
{
    CheckInputLocale();
    g_bIme = ImmIsIME(g_hklCurrent) != 0;
    g_bChineseIME = (GETPRIMLANG() == LANG_CHINESE) && g_bIme;

    HIMC himc;
    if (0 != (himc = ImmGetContext(g_hwndCurr)))
    {
        if (g_bChineseIME)
        {
            unsigned long dwConvMode, dwSentMode;
            ImmGetConversionStatus(himc, &dwConvMode, &dwSentMode);
            g_dwState = (dwConvMode & 1 /* IME_CMODE_NATIVE */) ? 1 /* IMEUI_STATE_ON */ : 2 /* IMEUI_STATE_ENGLISH */;
        }
        else
        {
            g_dwState = (g_bIme && ImmGetOpenStatus(himc) != 0) ? 1 /* IMEUI_STATE_ON */ : 0 /* IMEUI_STATE_OFF */;
        }
        ImmReleaseContext(g_hwndCurr, himc);
    }
    else
        g_dwState = 0;                              // IMEUI_STATE_OFF
}
#endif

// 0x00CB48A0
LPARAM __fastcall ImeUi_ProcessMessage( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, bool* trapped )
{
    HIMC himc;
    int len;
    static LPARAM lAlt = 0x80000000, lCtrl = 0x80000000, lShift = 0x80000000;

    const bool bInitialized = g_bInitialized;
    *trapped = false;
    if( !bInitialized || g_bDisableImeCompletely )
    {
        return 0;
    }

    switch( uMsg )
    {

        case WM_INPUTLANGCHANGE:
            {
 UINT uLang=GETPRIMLANG();
 CheckToggleState();
 SetImeApi();
 if(uLang!=GETPRIMLANG()) SetSupportLevel(GETPRIMLANG()==LANG_KOREAN?3:g_dwIMELevelSaved);
 HWND hwndImeDef=ImmGetDefaultIMEWnd(g_hwndCurr);
 if(hwndImeDef) {
  SendMessageA(hwndImeDef,WM_IME_CONTROL,IMC_OPENSTATUSWINDOW,0);
  SendMessageA(hwndImeDef,WM_IME_CONTROL,IMC_CLOSESTATUSWINDOW,0);
 }
}
            break;

        case WM_IME_SETCONTEXT:
            lParam = 0;
            break;

        case WM_IME_STARTCOMPOSITION:
            InitCompStringData();
            *trapped = true;
            break;

        case WM_IME_COMPOSITION:
        {
            LONG lRet;
            TCHAR szCompStr[COUNTOF(g_szCompositionString)];

            *trapped = true;
            himc = ImmGetContext( hWnd );
            if( !himc )
            {
                break;
            }

            if( lParam & GCS_RESULTSTR )
            {
                lRet = ( LONG )_ImmGetCompositionString( himc, GCS_RESULTSTR, szCompStr,
                                                         COUNTOF( szCompStr ) ) / sizeof( TCHAR );
                szCompStr[lRet] = 0;
                CancelCompString( g_hwndCurr, false, GetCharCount( szCompStr ) );
                lstrcpyW(g_szCompositionString,szCompStr);
                _SendCompString();
                InitCompStringData();
            }

            if( lParam & GCS_COMPSTR )
            {

                lRet = ( LONG )_ImmGetCompositionString( himc, GCS_COMPSTR, szCompStr,
                                                         COUNTOF( szCompStr ) ) / sizeof( TCHAR );
                szCompStr[lRet] = 0;

                CancelCompString( g_hwndCurr, false, GetCharCount( szCompStr ) );

                lstrcpyW(g_szCompositionString,szCompStr);
                lRet = _ImmGetCompositionString( himc, GCS_COMPATTR, g_szCompAttrString,
                                                 COUNTOF( g_szCompAttrString ) );
                g_szCompAttrString[lRet] = 0;
                
                if( GETLANG() == LANG_CHT && !GetImeId() )
                {
                    int i, chars = (int)lstrlenW( g_szCompositionString ) / ( 3 - sizeof( TCHAR ) );
                    if( chars )
                    {
                        g_dwCount = 4;
                        g_dwSelection = ( DWORD )-1;	

                        for( i = g_dwCount - 1; i >= 0; i-- )
                        {
                            if( i > chars - 1 )
                                g_szCandidate[i][0] = 0;
                            else
                            {
                                g_szCandidate[i][0] = g_szCompositionString[i];
                                g_szCandidate[i][1] = 0;
                            }
                        }
                        g_uCandPageSize = MAX_CANDLIST;
                        memset( g_szCompositionString, 0, 8 );
                        g_bReadingWindow = true;
                        g_bHorizontalReading=true;
                        if( g_bHorizontalReading )
                        {
                            g_iReadingError = -1;
                            g_szReadingString[0] = 0;
                            for( i = 0; i < g_dwCount; i++ )
                            {
                                if( g_dwSelection == ( DWORD )i )
                                    g_iReadingError = (int)lstrlenW( g_szReadingString );
                                LPCTSTR pszTmp = g_szCandidate[i];
                                lstrcatW(g_szReadingString,pszTmp);
                            }
                        }
                    }
                    else
                        g_dwCount = 0;
                }

                g_IMECursorBytes = _ImmGetCompositionString( himc, GCS_CURSORPOS, 0, 0 );
                g_IMECursorChars = GetCharCountFromBytes( g_szCompositionString, g_IMECursorBytes );

                if( g_dwIMELevel == 3 )
                {
                    
                    _SendCompString();
                    
                    len = GetCharCount( g_szCompositionString + g_IMECursorBytes );
                    SendControlKeys( VK_LEFT, len );
                }
            }
            _ImmReleaseContext( hWnd, himc );
        }
            break;

        case WM_IME_ENDCOMPOSITION:
            CancelCompString( g_hwndCurr );
            InitCompStringData();
            break;

        case WM_IME_NOTIFY:
            switch( wParam )
            {
                case IMN_SETCONVERSIONMODE:
                {
                    
                    static bool bNoReentrance = false;
                    if( LANG_CHT == GETLANG() && !bNoReentrance )
                    {
                        bNoReentrance = true;
                        DWORD dwConvMode, dwSentMode;
                        _ImmGetConversionStatus( g_himcOrg, &dwConvMode, &dwSentMode );
                        const DWORD dwFlag = IME_CMODE_SOFTKBD | IME_CMODE_SYMBOL;
                        if( dwConvMode & dwFlag )
                            _ImmSetConversionStatus( g_himcOrg, dwConvMode & ~dwFlag, dwSentMode );
                    }
                    bNoReentrance = false;
                }

                case IMN_SETOPENSTATUS:
                    CheckToggleState();
                    break;

                case IMN_OPENCANDIDATE:
                case IMN_CHANGECANDIDATE:
                    {
                        g_bCandList = true;
                        *trapped = true;
                        himc = _ImmGetContext( hWnd );
                        if( !himc )
                            break;

                        LPCANDIDATELIST lpCandList;
                        DWORD dwIndex, dwBufLen;

                        g_bReadingWindow = false;
                        dwIndex = 0;
                        dwBufLen = _GetCandidateList( himc, dwIndex, &lpCandList );

                        if( dwBufLen )
                        {
                            g_dwSelection = lpCandList->dwSelection;
                            g_dwCount = lpCandList->dwCount;

                            int startOfPage = 0;
                            if( GETLANG() == LANG_CHS && GetImeId() )
                            {

                                const int maxCandChar = 18 * ( 3 - sizeof( TCHAR ) );
                                UINT cChars = 0;
                                UINT i;
                                for( i = 0; i < g_dwCount; i++ )
                                {
                                    UINT uLen = (int)lstrlenW(
                                        ( LPTSTR )( (DWORD)lpCandList + lpCandList->dwOffset[i] ) ) +
                                        ( 3 - sizeof( TCHAR ) );
                                    if( uLen + cChars > maxCandChar )
                                    {
                                        if( i > g_dwSelection )
                                        {
                                            break;
                                        }
                                        startOfPage = i;
                                        cChars = uLen;
                                    }
                                    else
                                    {
                                        cChars += uLen;
                                    }
                                }
                                g_uCandPageSize = i - startOfPage;
                            }
                            else
                            {
                                g_uCandPageSize = (lpCandList->dwPageSize < MAX_CANDLIST ? lpCandList->dwPageSize : MAX_CANDLIST);
                                startOfPage = 
                                    ( g_dwSelection / g_uCandPageSize ) * g_uCandPageSize;
                            }

                            g_dwSelection = ( GETLANG() == LANG_CHS && !GetImeId() ) ? ( DWORD )-1
                                : g_dwSelection - startOfPage;

                            memset( &g_szCandidate, 0, sizeof( g_szCandidate ) );
                            for( UINT i = startOfPage, j = 0;
                                 ( DWORD )i < lpCandList->dwCount && j < g_uCandPageSize;
                                 i++, j++ )
                            {
                                ComposeCandidateLine( g_szCandidate[j], j+1,
                                                      ( LPTSTR )( (DWORD)lpCandList + lpCandList->dwOffset[i] ) );
                            }
                            ImeUiCallback_Free( ( HANDLE )lpCandList );
                            _ImmReleaseContext( hWnd, himc );

                            if( GETPRIMLANG() == LANG_KOREAN ||
                                (GETLANG() == LANG_CHT && !GetImeId()) )
                                g_dwSelection = ( DWORD )-1;
                        }
                        break;
                    }

                case IMN_CLOSECANDIDATE:
                    g_bCandList=false;
                    if(!g_bReadingWindow) {g_dwCount=0; memset(&g_szCandidate,0,sizeof(g_szCandidate));}
                    *trapped = true;
                    break;

                case IMN_PRIVATE:
                {
                    if( !g_bCandList )
                    {
                        GetReadingString( hWnd );
                    }
                    
                    DWORD dwId = GetImeId();
                    switch( dwId )
                    {
                        case IMEID_CHT_VER42:
                        case IMEID_CHT_VER43:
                        case IMEID_CHT_VER44:
                        case IMEID_CHS_VER41:
                        case IMEID_CHS_VER42:
                            if( ( lParam == 1 ) || ( lParam == 2 ) )
                            {
                                *trapped = true;
                            }
                            break;
                        case IMEID_CHT_VER50:
                        case IMEID_CHT_VER51:
                        case IMEID_CHT_VER52:
                        case IMEID_CHT_VER60:
                        case IMEID_CHS_VER53:
                            if( ( lParam == 16 ) || ( lParam == 17 ) || ( lParam == 26 ) || ( lParam == 27 ) ||
                                ( lParam == 28 ) )
                            {
                                *trapped = true;
                            }
                            break;
                    }
                }
                    break;

                default:
                    *trapped = true;
                    break;
            }
            break;

        case WM_KEYUP:
        case WM_SYSKEYUP:
            if( !( lAlt & 0x80000000 ) && wParam != VK_MENU && ( GetAsyncKeyState( VK_MENU ) & 0x8000 ) == 0 )
            {
                PostMessageA( GetFocus(), WM_KEYUP, ( WPARAM )VK_MENU, ( lAlt & 0x01ff0000 ) | 0xC0000001 );
            }
            else if( !( lCtrl & 0x80000000 ) && wParam != VK_CONTROL &&
                     ( GetAsyncKeyState( VK_CONTROL ) & 0x8000 ) == 0 )
            {
                PostMessageA( GetFocus(), WM_KEYUP, ( WPARAM )VK_CONTROL, ( lCtrl & 0x01ff0000 ) | 0xC0000001 );
            }
            else if( !( lShift & 0x80000000 ) && wParam != VK_SHIFT && ( GetAsyncKeyState( VK_SHIFT ) & 0x8000 ) == 0 )
            {
                PostMessageA( GetFocus(), WM_KEYUP, ( WPARAM )VK_SHIFT, ( lShift & 0x01ff0000 ) | 0xC0000001 );
            }

        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            {
                switch( wParam )
                {
                    case VK_MENU:
                        lAlt = lParam;
                        break;
                    case VK_SHIFT:
                        lShift = lParam;
                        break;
                    case VK_CONTROL:
                        lCtrl = lParam;
                        break;
                }
            }
            break;
    }
    return 0;
}

#ifndef FABLE_TEST_IMEUI_PLATFORM
// 0x00CB5130
void __fastcall ImeUi_EnableIme(bool bEnable)
{
    if (!g_bInitialized || !g_hwndCurr)
        return;
    if (g_bDisableImeCompletely)
        bEnable = false;

    if (g_hwndCurr == g_hwndMain)
    {
        HIMC himcDbg;
        himcDbg = ImmAssociateContext(g_hwndCurr, bEnable ? g_himcOrg : 0);
        (void)himcDbg;
    }
    g_bImeEnabled = bEnable;
    if (bEnable)
    {
        CheckToggleState();
    }
}

void __fastcall ImeUi_SetWindow(HWND hwnd)
{
    g_hwndCurr = hwnd;
}

// 0x00CB5180
bool __fastcall ImeUi_Initialize(HWND hwnd, bool bDisable)
{
    g_hwndMain = hwnd;

    g_osi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
    GetVersionExA(&g_osi);

    bool bUnicodeImm = false;
    // IMM in Windows NT (including NT 4.0 and later) and Windows 98 and later supports Unicode IMM
    if (g_osi.dwPlatformId == VER_PLATFORM_WIN32_NT ||
        (g_osi.dwMajorVersion > 4) ||
        (g_osi.dwMajorVersion == 4) && (g_osi.dwMinorVersion > 0))
    {
        bUnicodeImm = true;
    }

    HMODULE hImmDll = LoadLibraryA("imm32.dll");
    if (hImmDll)
    {
        _ImmLockIMC = (LPINPUTCONTEXT2 (__stdcall*)(HIMC hIMC))GetProcAddress(hImmDll, "ImmLockIMC");
        _ImmUnlockIMC = (int (__stdcall*)(HIMC hIMC))GetProcAddress(hImmDll, "ImmUnlockIMC");
        _ImmLockIMCC = (void* (__stdcall*)(HIMCC hIMCC))GetProcAddress(hImmDll, "ImmLockIMCC");
        _ImmUnlockIMCC = (int (__stdcall*)(HIMCC hIMCC))GetProcAddress(hImmDll, "ImmUnlockIMCC");
        int (__stdcall* _ImmDisableTextFrameService)(unsigned long) =
            (int (__stdcall*)(unsigned long))GetProcAddress(hImmDll, "ImmDisableTextFrameService");
        if (_ImmDisableTextFrameService)
        {
            _ImmDisableTextFrameService((unsigned long)-1);
        }
    }
    else
    {
        g_bDisableImeCompletely = true;
        return false;
    }

    if (bUnicodeImm)
    {
        _ImmGetCompositionString = ImmGetCompositionStringW;
        _ImmGetCandidateList = ImmGetCandidateListW;
        _GetCandidateList = GetCandidateList;
    }
    else
    {
        _ImmGetCandidateList = ImmGetCandidateListA;
        _ImmGetCompositionString = WA_ImmGetCompositionString;
        _GetCandidateList = WA_GetCandidateList;
    }

    if (!IsWindowUnicode(hwnd))
    {
        _SendCompString = SendCompString_Ansi;
    }
    else
    {
        _SendCompString = SendCompString;
        _SendMessage = SendMessageW;
    }

    // turn init flag on so that subsequent calls to ImeUi functions work.
    g_bInitialized = true;

    static bool bImcObtained = false;               // 0x0143E8DD
    if (!bImcObtained)
    {
        bImcObtained = true;
        ImeUi_SetWindow(g_hwndMain);
        g_himcOrg = ImmGetContext(g_hwndMain);
        ImmReleaseContext(g_hwndMain, g_himcOrg);
    }

    if (!g_himcOrg)
    {
        bDisable = true;
    }

    // the following pointers to function has to be initialized before this function is called.
    if (bDisable ||
        !ImeUiCallback_DrawRect ||
        !ImeUiCallback_Malloc ||
        !ImeUiCallback_Free ||
        !ImeUiCallback_DrawFans)
    {
        g_bDisableImeCompletely = true;
        ImeUi_EnableIme(false);
        g_bInitialized = bDisable;
        return false;
    }

    g_uCaretBlinkTime = GetCaretBlinkTime();

    g_CaretInfo.caretX = 0;
    g_CaretInfo.caretY = 0;
    g_CaretInfo.pFont = 0;
    g_CaretInfo.colorComp = 0;
    g_CaretInfo.colorCand = 0;
    g_CaretInfo.margins.left = 0;
    g_CaretInfo.margins.right = 640;
    g_CaretInfo.margins.top = 0;
    g_CaretInfo.margins.bottom = 480;

    CheckInputLocale();
    SetImeApi();
    ImeUi_SetSupportLevel(2);

    CheckToggleState();
    ImeUi_EnableIme(false);

    return true;
}
#endif
