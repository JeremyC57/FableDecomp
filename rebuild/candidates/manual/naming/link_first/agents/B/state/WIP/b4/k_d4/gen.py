import re,glob
R='/opt/fable_lane/p9_b4/x2/rebuild/src/compiled/'; D='/opt/fable_lane/p9_b4/k_d4/src/'
VR='#define FABLE_RETAIL_CBASEVIDEORENDERER\n#define FABLE_RETAIL_STRMBASE_TABLES\n#include "engine/CBaseVideoRenderer.h"\n'
PIN='#define FABLE_RETAIL_STRMBASE_TABLES\n#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23\n#include "engine/CBasePin.h"\n'
MEM='#include "engine/CMemAllocator.h"\n'
CPY='extern "C" __declspec(dllimport) unsigned short* __stdcall lstrcpynW(unsigned short* destination, const unsigned short* source, int length);   // IAT 0x0143FF08\n'
def src(a): return open(glob.glob(R+'00/*/*_%s.cpp'%a)[0],encoding='utf-8').read().replace('\r','')
def head(s,drop=()):
    L=[]
    for l in s.split('\n'):
        if not l.startswith('//'): break
        if l.startswith('// ----') or any(d in l for d in drop): continue
        L.append(l)
    return '\n'.join(L)+'\n'
def body(s,sig): i=s.index(sig); return s[i:].rstrip('\n')+'\n'
def put(a,h,inc,b):
    open(D+a+'.cpp','w').write(h+inc+'\n'+b)
LAY='// Layout: %s, opt-in FABLE_RETAIL_STRMBASE_TABLES (the SDK signatures of the interface slots).\n'
a='00ca6080'; s=src(a); put(a,head(s)+LAY%'engine/CBaseVideoRenderer.h',VR+'''long __stdcall GetInterface(IUnknown* unknown, void** ppv);                 // 0x00CACBE0 (combase.cpp)
extern "C" const GUID IID_IQualProp;                                         // 0x012AAB04
extern "C" const GUID IID_IQualityControl;                                   // 0x012A99B4
''',body(s,'long __stdcall CBaseVideoRenderer::Non'))
a='00ca6620'; s=src(a); put(a,head(s)+LAY%'engine/CBaseVideoRenderer.h',VR+'''struct HWND__;
unsigned long __stdcall WaitDispatchingMessages(void* hObject, unsigned long dwWait, HWND__* hwnd = 0, unsigned int uMsg = 0, void* hEvent = 0);   // 0x00CB09A0 (wxutil.cpp)
#define VFW_S_STATE_INTERMEDIATE ((long)0x00040237L)
#define WAIT_TIMEOUT 258L
''',body(s,'long __stdcall CBaseRenderer::GetState'))
a='00ca7620'; s=src(a); put(a,head(s)+LAY%'engine/CBaseVideoRenderer.h',VR,body(s,'long __stdcall CBaseFilter::GetClassID').replace('CLSID*','GUID*'))
a='00ca77f0'; s=src(a); put(a,head(s)+LAY%'engine/CBaseVideoRenderer.h',VR+'struct _FilterInfo { unsigned short achName[128]; IFilterGraph* pGraph; };     // strmif.h\nstruct IFilterGraph : public IUnknown { };                                   // strmif.h (only AddRef is used)\n'+CPY,
  body(s,'HRESULT_T __stdcall CBaseFilter::Query').replace('(HRESULT_T)0x80004003L;             ','E_POINTER;').replace('HRESULT_T','long'))
a='00ca8420'; s=src(a); put(a,head(s)+LAY%'engine/CBasePin.h',PIN+CPY,body(s,'HRESULT __stdcall CBasePin::Query').replace('(HRESULT)0x80004003L','E_POINTER').replace('HRESULT','long').replace('sizeof(WCHAR)','sizeof(pInfo->achName[0])').replace('PIN_INFO*','_PinInfo*'))
a='00ca9ec0'; s=src(a); put(a,head(s)+'// Layout: engine/CMemAllocator.h.\n',MEM,body(s,'HRESULT __stdcall CBaseAllocator::').replace('(HRESULT)0x80004003L','E_POINTER').replace('HRESULT','long').replace('ALLOCATOR_PROPERTIES*','_AllocatorProperties*'))
a='00caa290'; s=src(a); si=s[s.index('struct SYSTEM_INFO'):]; si=si[:si.index('extern "C"')]
b=body(s,'HRESULT __stdcall CMemAllocator::Set').replace('HRESULT','long').replace('ALLOCATOR_PROPERTIES','_AllocatorProperties').replace('LONG l','long l').replace('m_lFree.GetCount()','m_lFree.m_nOnList')
b=b.replace('CheckPointer(pActual, E_POINTER);','if (pActual == 0) return E_POINTER;          // CheckPointer') if 0 else b
si=si.replace('DWORD','unsigned long')
put(a,head(s,())+'// Layout: engine/CMemAllocator.h.\n',MEM+si+'''extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO* lpSystemInfo);   // IAT 0x0143FE4C
extern "C" void* __cdecl memset(void* dst, int c, unsigned int n);
#pragma intrinsic(memset)
#define ZeroMemory(Destination, Length) memset((Destination), 0, (Length))
#define TRUE 1
#define VFW_E_BADALIGN            ((long)0x8004020EL)
#define VFW_E_ALREADY_COMMITTED   ((long)0x8004020FL)
#define VFW_E_BUFFERS_OUTSTANDING ((long)0x80040210L)
''',b)
