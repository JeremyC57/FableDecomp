"""mkunit.py : one file ImeUi.cpp out of the landed rows (trial) -> w/IME/unit.cpp"""
import glob,re,sys
C='w/tw2/rebuild/src/compiled/00/cb/'; g=lambda a:open(glob.glob(C+'*_%s.cpp'%a)[0]).read()
def cut(a,i,j=None):
    t=g(a); x=t.index('\n'+i)+1; y=t.index('\n'+j,x) if j else len(t); return t[x:y].rstrip()+'\n'
P=g('00cb48a0'); pre=P[P.index('#define COUNTOF'):P.index('extern "C" HIMC __stdcall ImmGetContext(HWND);')]
body48=P[P.index('LPARAM __fastcall ImeUi_ProcessMessage'):P.index('struct tagSIZE')].rstrip()+'\n'
ren=P[P.index('struct tagSIZE'):]; renbody=ren[ren.index('void __fastcall ImeUi_RenderUI'):ren.index('#undef FABLE')].rstrip()+'\n'
ski=ren[:ren.index('extern IMEUI_APPEARANCE gSkinIME')]
O=[]; A=O.append
A('#include "engine/ImeUiInputContext.h"\n#include <string.h>\n#include <malloc.h>\n#include <excpt.h>\n')
A('''typedef long LONG; typedef long LPARAM; typedef long LRESULT; typedef long HRESULT; typedef unsigned long ULONG; typedef unsigned long LCID;
typedef void* HANDLE; typedef void* LPVOID; typedef UINT WPARAM; typedef unsigned short TCHAR; typedef TCHAR* LPTSTR;
struct HKEY__; typedef HKEY__* HKEY;
struct HINSTANCE__; typedef HINSTANCE__* HMODULE;
typedef int (__stdcall* FARPROC)();
struct tagCANDIDATELIST { DWORD dwSize,dwStyle,dwCount,dwSelection,dwPageStart,dwPageSize,dwOffset[1]; };
typedef tagCANDIDATELIST* LPCANDIDATELIST;
struct tagMSG { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; }; typedef tagMSG MSG;
''')
A(pre)
A('''#define TRUE 1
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
''')
A(P[P.index('extern "C" HIMC __stdcall ImmGetContext(HWND);'):P.index('bool g_bInitialized;\n')])
A('''extern "C" double __cdecl sin(double);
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
''')
A('''extern "C" FABLE_IMEUI_IMPORT int __stdcall PeekMessageA(MSG*,HWND,UINT,UINT,UINT);
extern "C" FABLE_IMEUI_IMPORT int __stdcall GetMessageA(MSG*,HWND,UINT,UINT);
extern "C" FABLE_IMEUI_IMPORT int __stdcall TranslateMessage(const MSG*);
extern "C" FABLE_IMEUI_IMPORT LRESULT __stdcall DispatchMessageA(const MSG*);
extern "C" FABLE_IMEUI_IMPORT void __stdcall PostQuitMessage(int);
''')
A(cut('00cb3570','struct _GUID','typedef struct _OSVERSIONINFOA'))
A(cut('00cb3570','struct IUnknown','extern "C" HWND'))
A(cut('00cb3570','extern "C" __declspec(dllimport) HRESULT __stdcall CoInitialize','extern "C" __declspec(dllimport) int __stdcall lstrlenA').replace('__declspec(dllimport)','FABLE_IMEUI_IMPORT'))
A(cut('00cb3570','extern "C" const CLSID CLSID','extern OSVERSIONINFOA'))
A(cut('00cb28f0','struct VS_FIXEDFILEINFO','extern "C"'))
A(P[P.index('bool g_bInitialized;\n'):P.index('#define _ImmGetContext')])
A('''extern bool g_bImeEnabled,g_bCaretDraw,g_bFinalizeProcessing,g_bIme,g_bChineseIME;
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
''')
A(P[P.index('#define _ImmGetContext'):P.index('static void SendControlKeys')].replace('#define GetCharCount(p)','#define IsNT() (g_osi.dwPlatformId==2)\n#define GetCharCount(p)'))
m={}
def f(a,i,j=None): A('\n'+cut(a,i,j))
f('00cb21a0','static unsigned long _strtoul','void __fastcall CheckInputLocale')
f('00cb2230','void __fastcall SendCompString_Ansi')
f('00cb2310','unsigned long __fastcall WA_GetCandidateList')
A('\n#define GCS_RESULTSTR_ 0x800\n'); f('00cb2440','long __stdcall WA_ImmGetCompositionString')
f('00cb48a0','static void ComposeCandidateLine','static void SetSupportLevel')
f('00cb25f0','void __fastcall SendCompString()')
f('00cb2670','unsigned long __fastcall GetCandidateList')
f('00cb48a0','static void SendControlKeys','#pragma auto_inline(off)')
A('\n'+cut('00cb48a0','#pragma auto_inline(off)','static void ComposeCandidateLine'))
A('\n'+ren[ren.index('static void DrawCaret'):ren.index('void __fastcall ImeUi_RenderUI')])
f('00cb2860','void __fastcall ImeUi_SetCaretPosition'); f('00cb2880','void __fastcall ImeUi_SetCompStringAppearance'); f('00cb28e0','bool __fastcall ImeUi_IsEnabled')
f('00cb28f0','DWORD __stdcall GetImeId(','extern "C" __declspec(dllimport) HKL')
f('00cb2b90','bool __fastcall ImeUi_IgnoreHotKey')
f('00cb2c60','void __fastcall ImeUi_FinalizeString')
f('00cb2d20','void __fastcall SetCompStringColor')
f('00cb48a0','static void SetSupportLevel','LPARAM __fastcall ImeUi_ProcessMessage')
f('00cb5180','void __fastcall ImeUi_SetSupportLevel','bool __fastcall ImeUi_Initialize')
f('00cb2e20','void __fastcall ImeUi_SetAppearance'); f('00cb2ec0','bool __fastcall ImeUi_GetCaretStatus'); f('00cb2ee0','void __fastcall ImeUi_SetScreenDimension'); f('00cb2f00','void __fastcall _PumpMessage')
f('00cb2f80','static void DrawImeIndicator','extern bool g_bInitialized')
f('00cb3420','static __declspec(noinline) void __stdcall GetReadingWindowOrientation','// Reduced stand-in')
f('00cb3570','void __fastcall ImeUi_ToggleLanguageBar'); f('00cb36e0','void __fastcall SetImeApi')
f('00cb21a0','void __fastcall CheckInputLocale')
A('\n#if defined(FABLE_TEST_IMEUI_PLATFORM) && !defined(_MSC_VER)\n#define TEXT(x) FixtureText(x)\n#else\n#define TEXT(x) L##x\n#endif\nstruct tagSIZE {long cx,cy;}; typedef tagSIZE SIZE;\n'+''.join('#define %s\n'%x for x in ('IMEID_LANG(x) ((x)&0xffff)','ATTR_INPUT 0','ATTR_TARGET_CONVERTED 1','ATTR_CONVERTED 2','ATTR_TARGET_NOTCONVERTED 3','ATTR_INPUT_ERROR 4','POSITION_UNINITIALIZED 0')))
A('\n'+renbody)
f('00cb4340','void __stdcall GetReadingString(HWND hWnd)\n{'); f('00cb47c0','void __fastcall CheckToggleState'); A('\n'+body48)
f('00cb5130','void __fastcall ImeUi_EnableIme'); f('00cb5180','void __fastcall ImeUi_SetWindow','static void SetSupportLevel'); f('00cb5180','bool __fastcall ImeUi_Initialize')
t=''.join(O).replace('#define GCS_RESULTSTR_ 0x800\n','')
a='#define IMEID_LANG(x) ((x)&0xffff)\n'; t=t.replace(a,''); t=t.replace('#define IMEID_VER(id)',a+'#define IMEID_VER(id)')
import re; t=re.sub(r'^#pragma auto_inline\(o[nf]*\)\n','',t,flags=re.M).replace('static __declspec(noinline)','static')
open('w/IME/unit.cpp','w').write(t); print(len(t.split('\n')))
