// CMemAllocator::SetProperties(ALLOCATOR_PROPERTIES* pRequest, ALLOCATOR_PROPERTIES* pActual) -- DirectShow BaseClasses (amfilter.cpp): under the allocator lock, zero pActual, check the requested alignment against the system allocation granularity, refuse while committed or with buffers outstanding, then round the buffer size up to the alignment (prefix included) and record and report the agreed count, size, alignment and prefix
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?SetProperties@CMemAllocator@@UAGJPAU_AllocatorProperties@@0@Z -- 281 bytes verified against Fable.exe 0x00CAA290
// Leaf: ?SetProperties@CMemAllocator@@UAGJPAU_AllocatorProperties@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAA290, 281 bytes, STDMETHODIMP: `this` on the stack is the IMemAllocatorCallbackTemp
//   subobject (+0x0C), `ret 0Ch`; the CCritSec base at +0x10 (`lea ebx,[esi+4]` behind the null test of the full object).
// Identity: slot 3 (SetProperties) of the IMemAllocatorCallbackTemp vtable 0x012BF810 that CMemAllocator::CreateInstance
//   0x00CAC9D0 stores (its other slots are the landed CBaseAllocator::GetProperties 0x00CA9EC0, Commit, Decommit, GetBuffer,
//   ReleaseBuffer, SetNotify, GetFreeCount). The body is CMemAllocator's override, not CBaseAllocator's: GetSystemInfo and
//   the `cbAlign == 0 || (dwAllocationGranularity & (cbAlign - 1))` check, only pActual null-checked (strmbase has no RTTI or
//   PDB; the names are the BaseClasses source's). The manifest label "AllocateAndValidateMemoryRange" is descriptive.
// Callees: EnterCriticalSection [0x0143FE0C], GetSystemInfo [0x0143FE4C], LeaveCriticalSection [0x0143FE10] (CAutoLock).
// Results: E_POINTER 0x80004003, VFW_E_BADALIGN 0x8004020E, VFW_E_ALREADY_COMMITTED 0x8004020F, VFW_E_BUFFERS_OUTSTANDING
//   0x80040210, NOERROR.
// Shape: the DX9-era source verbatim (the DbgLog / ASSERT / ValidateReadWritePtr lines are empty in release);
//   ZeroMemory -> memset intrinsic (four zero dwords through a copy of pActual), SYSTEM_INFO in the 0x24-byte frame,
//   the chained `pActual->x = m_x = ...` stores member first.
// Model: the landed strmbase model of CBaseAllocator::GetProperties 0x00CA9EC0 (object offsets m_lFree.m_nOnList +0x2C,
//   m_lCount +0x38, m_lAllocated +0x3C, m_lSize +0x40, m_lAlignment +0x44, m_lPrefix +0x48, m_bChanged +0x4C,
//   m_bCommitted +0x50), plus CMemAllocator's m_pBuffer +0x60. engine/CBaseObject.h is Fable's own class, not strmbase's.
// Layout: engine/CMemAllocator.h.
#include "engine/CMemAllocator.h"
struct SYSTEM_INFO {                              // winbase.h, 0x24 bytes
    unsigned short wProcessorArchitecture;
    unsigned short wReserved;
    unsigned long dwPageSize;
    void* lpMinimumApplicationAddress;
    void* lpMaximumApplicationAddress;
    unsigned long dwActiveProcessorMask;
    unsigned long dwNumberOfProcessors;
    unsigned long dwProcessorType;
    unsigned long dwAllocationGranularity;                // +0x1C
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO* lpSystemInfo);   // IAT 0x0143FE4C
extern "C" void* __cdecl memset(void* dst, int c, unsigned int n);
#pragma intrinsic(memset)
#define ZeroMemory(Destination, Length) memset((Destination), 0, (Length))
#define TRUE 1
#define VFW_E_BADALIGN            ((long)0x8004020EL)
#define VFW_E_ALREADY_COMMITTED   ((long)0x8004020FL)
#define VFW_E_BUFFERS_OUTSTANDING ((long)0x80040210L)

long __stdcall CMemAllocator::SetProperties(_AllocatorProperties* pRequest, _AllocatorProperties* pActual)
{
    CheckPointer(pActual, E_POINTER);
    CAutoLock cObjectLock(this);

    ZeroMemory(pActual, sizeof(_AllocatorProperties));

    SYSTEM_INFO SysInfo;
    GetSystemInfo(&SysInfo);

    /*  Check the alignment requested */
    if (pRequest->cbAlign == 0 ||
        (SysInfo.dwAllocationGranularity & (pRequest->cbAlign - 1)) != 0) {
        return VFW_E_BADALIGN;
    }

    /* Can't do this if already committed */
    if (m_bCommitted == TRUE) {
        return VFW_E_ALREADY_COMMITTED;
    }

    /* Must be no outstanding buffers */
    if (m_lFree.m_nOnList < m_lAllocated) {
        return VFW_E_BUFFERS_OUTSTANDING;
    }

    // round length up to alignment - remember that prefix is included in the alignment
    long lSize = pRequest->cbBuffer + pRequest->cbPrefix;
    long lRemainder = lSize % pRequest->cbAlign;
    if (lRemainder != 0) {
        lSize = lSize - lRemainder + pRequest->cbAlign;
    }
    pActual->cbBuffer = m_lSize = (lSize - pRequest->cbPrefix);

    pActual->cBuffers = m_lCount = pRequest->cBuffers;
    pActual->cbAlign = m_lAlignment = pRequest->cbAlign;
    pActual->cbPrefix = m_lPrefix = pRequest->cbPrefix;

    m_bChanged = TRUE;
    return NOERROR;
}
