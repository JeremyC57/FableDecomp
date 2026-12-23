// CBaseFilter::QueryFilterInfo(FILTER_INFO* info) -- the DirectShow base-class IBaseFilter method linked into Fable for CTextureRenderer (its IBaseFilter vtable 0x0129D04C, slot 12): E_POINTER for a null info, else copy the filter name (lstrcpynW, 128 WCHARs, or an empty name), hand out the filter graph with an AddRef and return NOERROR
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?QueryFilterInfo@CBaseFilter@@UAGJPAU_FilterInfo@@@Z -- 81 bytes verified against Fable.exe 0x00CA77F0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CA77F0, length 81 bytes.
// Leaf: ?QueryFilterInfo@CBaseFilter@@UAGJPAU_FilterInfo@@@Z
// Callees: kernel32!lstrcpynW (`call [__imp]` @ 0x0143FF08), IFilterGraph::AddRef (COM slot 1, `this` pushed).
// Shape: a COM method (`__stdcall`, `this` = the IBaseFilter sub-object as the first stack argument, `ret 8`):
// the CheckPointer early-out comes first (`test edi,edi ; jne` + `mov eax,80004003h ; pop edi ; ret 8`), the
// name at +0x30 and the graph at +0x34 relative to the IBaseFilter sub-object (+0x3c/+0x40 in CBaseFilter),
// the graph member read twice (the store through `info` may alias it), `xor eax,eax`. The manifest label
// "CSurface::CSurface" is propagated; the strmbase classes are not in the game PDB, so they are modelled from
// the DirectShow SDK layout (CUnknown, IBaseFilter at +0x0c, IAMovieSetup at +0x10, the filter state after).
// Layout: engine/CBaseVideoRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the SDK signatures of the interface slots).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CBaseVideoRenderer.h"
struct _FilterInfo { unsigned short achName[128]; IFilterGraph* pGraph; };     // strmif.h
struct IFilterGraph : public IUnknown { };                                   // strmif.h (only AddRef is used)
extern "C" __declspec(dllimport) unsigned short* __stdcall lstrcpynW(unsigned short* destination, const unsigned short* source, int length);   // IAT 0x0143FF08

long __stdcall CBaseFilter::QueryFilterInfo(_FilterInfo* info)
{
    if (info == 0)
        return E_POINTER; // E_POINTER (CheckPointer)
    if (m_pName)
        lstrcpynW(info->achName, m_pName, 128);
    else
        info->achName[0] = 0;
    info->pGraph = m_pGraph;
    if (m_pGraph)
        m_pGraph->AddRef();
    return 0;                                      // NOERROR
}
