"""mkime.py : DrawImeIndicator goes into the ImeUi.cpp file of 00cb48a0 (rows 00cb38e0 and 00cb2f80 become thin), GetReadingWindowOrientation into the file of 00cb4340 (00cb3420 thin)"""
import os,subprocess
W=os.environ['W']; K=os.environ['L']+'/kit_C_STRONG_1'; C='rebuild/src/compiled/00/cb/'
g=lambda p:subprocess.check_output(['git','show','HEAD:'+C+p],cwd=W,text=True)
A='global_00cb2f80_00cb2f80.cpp'; HA='global_ImeUiProcessMessage_00cb48a0.cpp'; RA='global_ImeUiRenderUI_00cb38e0.cpp'; B='global_GetReadingWindowOrientation_00cb3420.cpp'; HB='global_00cb4340_00cb4340.cpp'
os.makedirs(K+'/st/'+C,exist_ok=True)
def put(n,t): open(K+'/st/'+C+n,'w').write(t)
def rep(t,a,b,n=1):
    assert t.count(a)==n,(a,t.count(a)); return t.replace(a,b)
def thin(src,home,note):
    head=[]
    for l in src.split('\n'):
        if not l.startswith('//'): break
        head.append(l)
    return '\n'.join(head)+'\n'+note+'#include "../'+C[8:]+home+'"\n'
# DrawImeIndicator -> the file of ImeUi_RenderUI
a=g(A); h=g(HA)
i=a.index('static void DrawImeIndicator()'); j=a.index('\nextern bool g_bInitialized'); body=a[i:j].rstrip()+'\n'
decl='''extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin,cos)
extern DWORD g_dwState;
extern DWORD swirl;
extern double lastSwirl;
extern LPCTSTR g_pszIndicatior;
extern LPCTSTR g_aszIndicator[];
extern void (__fastcall *ImeUiCallback_DrawFans)(const IMEUI_VERTEX*,UINT);
// DrawImeIndicator 0x00CB2F80, a static of ImeUi.cpp with one caller, ImeUi_RenderUI below (call 0x%s); the rows of both include this file.
'''
h=rep(h,'void __fastcall DrawImeIndicator();\n',decl%os.environ.get('CALLA','00CB3947')+body)
put(HA,h)
put(A,thin(rep(a,'// Flags: /Gr\n','// Flags: /Gr /GS\n'),HA,'''// Option S thin row: ImeUi.cpp is one file of the SDK, and DrawImeIndicator is its static. The body stands in the file that holds
//   its only caller, ImeUi_RenderUI 0x00CB38E0 (the file of ImeUi_ProcessMessage 0x00CB48A0), which this row includes and adds no code to.
'''))
put(RA,thin(g(RA),HA,'''// Option S thin row: ImeUi.cpp is one file of the SDK. The body stands in the file of ImeUi_ProcessMessage 0x00CB48A0, which already held the same
//   text; this row includes it and adds no code.
'''))
# GetReadingWindowOrientation -> the file of GetReadingString
b=g(B); h=g(HB)
i=b.index('static __declspec(noinline) void __stdcall GetReadingWindowOrientation'); j=b.index('\n// Reduced stand-in for ImeUi.cpp'); body=b[i:j].rstrip()+'\n'
decl='''typedef long LONG;
struct HKEY__; typedef HKEY__* HKEY;
extern "C" __declspec(dllimport) char* __stdcall lstrcpyA(char*,const char*);                          // [0x0143FD80]
extern "C" __declspec(dllimport) char* __stdcall lstrcatA(char*,const char*);                          // [0x0143FD84]
extern "C" __declspec(dllimport) LONG __stdcall RegOpenKeyExA(HKEY,const char*,DWORD,DWORD,HKEY*);     // [0x0143FC08]
extern "C" __declspec(dllimport) LONG __stdcall RegQueryValueExA(HKEY,const char*,DWORD*,DWORD*,BYTE*,DWORD*);   // [0x0143FBEC]
extern "C" __declspec(dllimport) LONG __stdcall RegCloseKey(HKEY);                                     // [0x0143FBFC]
static HKL g_hklCurrent;            // 0x0143E8B8, file static of ImeUi.cpp
#define MAX_PATH                260
#define ERROR_SUCCESS           0L
#define KEY_READ                0x20019
#define HKEY_CURRENT_USER       ((HKEY)(unsigned long)0x80000001)
#define LANG_CHT                0x0404
#define _CHT_HKL_NEW_CHANG_JIE  ((HKL)0xE0090404)
#define _CHS_HKL                ((HKL)0xE00E0804)
#define MAKEIMEVERSION(major, minor) ((DWORD)(((BYTE)(major) << 24) | ((BYTE)(minor) << 16)))
#define IMEID_VER(id)           ((id) & 0xffff0000)
#define IMEID_LANG(id)          ((id) & 0x0000ffff)
// GetReadingWindowOrientation 0x00CB3420, a static of ImeUi.cpp with one caller, GetReadingString below (call 0x00CB472A); its row
// includes this file. Like GetImeId it pops its argument itself: __stdcall here.
'''
h=rep(h,'void __stdcall GetReadingWindowOrientation(DWORD);\n','')
h=rep(h,'void __stdcall GetReadingString(HWND hWnd)\n{',decl+body+'\nvoid __stdcall GetReadingString(HWND hWnd)\n{')
h=rep(h,'// Flags: /Gr\n','// Flags: /Gr /GS\n'); put(HB,h)
t=thin(rep(b,'// Flags: /GS\n','// Flags: /Gr /GS\n'),HB,'''// Option S thin row: the body stands in the file of its only caller, GetReadingString 0x00CB4340, which this row includes and adds no
//   code to.
''')
i=t.index('// Shape: '); j=t.index('// Option S thin row'); t=t[:i]+'''// Shape: the SDK body verbatim. It matches as a `static __declspec(noinline)` with its caller in the same file (as in ImeUi.cpp):
//   declared extern __stdcall it compiles to 330 bytes (g_hklCurrent in eax, dwId loaded late).
'''+t[j:]
put(B,t)
