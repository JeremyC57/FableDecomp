// CBaseAllocator::GetProperties(ALLOCATOR_PROPERTIES*) -- DirectShow BaseClasses (amfilter.cpp): E_POINTER for a null pointer; under the allocator's own lock copy the agreed size, count, alignment and prefix; S_OK
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?GetProperties@CBaseAllocator@@UAGJPAU_AllocatorProperties@@@Z -- 83 bytes verified against Fable.exe 0x00CA9EC0
// Leaf: ?GetProperties@CBaseAllocator@@UAGJPAU_AllocatorProperties@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA9EC0, 83 bytes (+13 int3), STDMETHODIMP: `this` on the stack is the
// IMemAllocatorCallbackTemp subobject (+0x0C), `ret 8`; CCritSec base at +0x10 (`lea ebx,[esi+4]` behind the null test of the full object).
// Members (object offsets): m_lCount +0x38, m_lSize +0x40, m_lAlignment +0x44, m_lPrefix +0x48.
// Callees: Enter/LeaveCriticalSection (IAT). Manifest label "GetVectorFields_Locked" is descriptive.
// Layout: engine/CMemAllocator.h.
#include "engine/CMemAllocator.h"

long __stdcall CBaseAllocator::GetProperties(_AllocatorProperties* pActual)
{
    if (pActual == 0) return E_POINTER;   // CheckPointer(pActual, E_POINTER)

    CAutoLock cObjectLock(this);
    pActual->cbBuffer = m_lSize;
    pActual->cBuffers = m_lCount;
    pActual->cbAlign = m_lAlignment;
    pActual->cbPrefix = m_lPrefix;
    return 0;
}
