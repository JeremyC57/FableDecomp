// CBaseFilter::~CBaseFilter() -- strmbase amfilter.cpp: delete the filter name, release and clear the reference clock, then the CUnknown base
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??1CBaseFilter@@UAE@XZ -- 101 bytes verified against Fable.exe 0x00CAAAC0
// Leaf: ??1CBaseFilter@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Vendor naming V2 (plan phase 1, one address, one name; V1 decision D2): 0x00CACAF0 ??1CMyBaseObject@@QAE@XZ: the +4 subobject is strmbase's CMyBaseObject (combase.h CBaseObject renamed; RTTI of vtable 0x0129D08C)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CAAAC0, oracle length 101 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov eax,[esi+3Ch] ; push eax ; mov dword ptr [esp+14h],0 ; call operator delete ; mov eax,[esi+18h] ; add esp,4 ; test eax,eax ; je skip ; mov ecx,[eax] ; push eax ; call [ecx+8] ; mov dword ptr [esi+18h],0 ; skip: lea ecx,[esi+4] ; mov dword ptr [esp+10h],-1 ; call ~CMyBaseObject ; mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Funclet fix (2026-11-09, chunk 896): retail's unwind funclet 0x01216E60 is `mov ecx,[ebp-10h] ; jmp 0x00CA7780` (CUnknown::~CUnknown on `this`): strmbase's CUnknown is a BASE at +0 (AM_NOVTABLE, virtual ~CUnknown() {}). The destructor is virtual; novtable keeps it free of vtable stores, as in amfilter.h.
// Callers: ~CBaseRenderer 0x00CA6370 and the funclets 0x012169C0, 0x012169F0, all under this name.
// Layout: engine/CBaseVideoRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (CUnknown and CBaseFilter AM_NOVTABLE, ~CUnknown inline).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CBaseVideoRenderer.h"

CBaseFilter::~CBaseFilter()
{
    delete[] m_pName;
    if (m_pClock) {
        m_pClock->Release();
        m_pClock = 0;
    }
}
