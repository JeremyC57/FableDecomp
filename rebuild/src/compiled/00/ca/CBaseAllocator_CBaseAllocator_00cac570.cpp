// CBaseAllocator::CBaseAllocator(TCHAR* pName, IUnknown* pUnk, HRESULT* phr, BOOL bEvent, BOOL fEnableReleaseCallback) -- DirectShow BaseClasses (amfilter.cpp) allocator constructor, #ifdef UNICODE CHAR overload: CUnknown base, the CCritSec lock initialised, empty free list, every counter and flag 0, the release-callback flag stored; with bEvent a semaphore (0, 0x7FFFFFFF) is created and a failure reports E_OUTOFMEMORY
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ??0CBaseAllocator@@QAE@PAGPAUIUnknown@@PAJHH@Z -- 130 bytes verified against Fable.exe 0x00CAC570
// Leaf: ??0CBaseAllocator@@QAE@PAGPAUIUnknown@@PAJHH@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CAC570, 130 bytes, thiscall `ret 0x14`, returns this; no vtable store (AM_NOVTABLE).
// Identity (proven): the body is amfilter.cpp's CBaseAllocator constructor member for member (the CSampleList pair at
//   +0x28, m_hSem +0x30 ... m_pNotify +0x58, m_fEnableReleaseCallback +0x5C, CreateSemaphore(NULL, 0, 0x7FFFFFFF, NULL),
//   *phr = E_OUTOFMEMORY); the CUnknown it calls, 0x00CACC80, is bound as ??0CUnknown@@QAE@PBDPAUIUnknown@@@Z (the CHAR
//   overload) in reloc_bindings, so this is the CHAR overload; its twin 0x00CABAE0 calls the WCHAR CUnknown 0x00CACB80.
//   Source order (TCHAR overload first, then the #ifdef UNICODE CHAR overload) matches the address order.
// Label: the manifest's "sub_00cac570" is a gap-scan placeholder.
// Callees: CUnknown::CUnknown(const WCHAR*, IUnknown*) 0x00CACC80; InitializeCriticalSection (IAT 0x0143FEE4);
//   CreateSemaphoreW (IAT 0x0143FE54).
// B_SH_DSHOW_CTORS (2026-12-22): the object-name parameter is WCHAR*: this is the overload that calls CUnknown(LPCWSTR, IUnknown*) 0x00CACC80. Bytes unchanged.
// Thin row (kit C_DSHOWTAB_1, 2026-12-25): the constructor stands in the file of CMemAllocator::CreateInstance 0x00CAC9D0, which expands it, as both stand in amfilter.cpp.
#include "../src/compiled/00/ca/CMemAllocator_CreateInstance_00cac9d0.cpp"
