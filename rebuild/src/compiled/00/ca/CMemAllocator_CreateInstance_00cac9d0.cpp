// CMemAllocator::CreateInstance -- allocate DirectShow memory allocator, initialize lock/free-list/semaphore and buffer; retail00cac9d0 212bytes. Propagated engine label rejected: CUnknown00cacc80, criticalsection import0143fee4, CreateSemaphoreW0143fe54, vtables012bf83c/012bf810 match allocator destructor00caa410. This is no-RTTI strmbase; CMemAllocator owner inferred from allocator methods and buffer+60. No shared class header exists.
// Leaf: ?CreateInstance@CMemAllocator@@SGPAVCUnknown@@PAUIUnknown@@PAJ@Z
// Name fix (agentNF24, land1011de): the stand-ins CMemAllocatorNative / CBaseAllocatorNative / CUnknownAllocator respelled with the strmbase
//   class names (vendor amfilter.cpp / combase.h): the static CMemAllocator::CreateInstance (was a free CreateInstance returning
//   CMemAllocatorNative*), vtables 0x012BF83C / 0x012BF810 ??_7CMemAllocator@@6BCUnknown@@@ / ??_7CMemAllocator@@6BIMemAllocatorCallbackTemp@@@
//   (agentFAM08, as the renamed ~CMemAllocator 0x00CAA410 binds them) and ??0CUnknown@@QAE@PBGPAUIUnknown@@@Z 0x00CACC80 (as 0x00CAC830 binds it).
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?CreateInstance@CMemAllocator@@SGPAVCUnknown@@PAUIUnknown@@PAJ@Z -- 212 bytes verified against Fable.exe 0x00CAC9D0
// Flags: /EHsc
// B_SH_DSHOW_CTORS (2026-12-22): the CUnknown constructor it calls is the wide overload, CUnknown(LPCWSTR, IUnknown*) 0x00CACC80. Bytes unchanged.
#define FABLE_RETAIL_CMEMALLOCATOR_CTORS
#include "engine/CMemAllocator.h"
void* __cdecl operator new(unsigned int size);     // 0x00BFE9AC

CBaseAllocator::CBaseAllocator(unsigned short* pName, IUnknown* pUnk, long* phr, int bEvent, int fEnableReleaseCallback)
    : CUnknown(pName, pUnk),
      m_lAllocated(0),
      m_bChanged(0),
      m_bCommitted(0),
      m_bDecommitInProgress(0),
      m_lSize(0),
      m_lCount(0),
      m_lAlignment(0),
      m_lPrefix(0),
      m_hSem(0),
      m_lWaiting(0),
      m_fEnableReleaseCallback(fEnableReleaseCallback),
      m_pNotify(0)
{
    if (bEvent) {
        m_hSem = CreateSemaphoreW(0, 0, 0x7FFFFFFF, 0);
        if (m_hSem == 0) {
            *phr = E_OUTOFMEMORY;
            return;
        }
    }
}

CMemAllocator::CMemAllocator(unsigned short* pName, IUnknown* pUnk, long* phr)
    : CBaseAllocator(pName, pUnk, phr, 1, 1),
      m_pBuffer(0)
{
}

CUnknown* __stdcall CMemAllocator::CreateInstance(IUnknown* pUnk, long* phr)
{
    return new CMemAllocator(0, pUnk, phr);
}
