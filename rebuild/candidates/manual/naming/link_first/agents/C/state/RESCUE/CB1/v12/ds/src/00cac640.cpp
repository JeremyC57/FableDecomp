// CMemAllocator::Alloc() -- DirectShow BaseClasses (amfilter.cpp, DX9 SDK era): under the allocator lock, check SetProperties was called (CBaseAllocator::Alloc: VFW_E_SIZENOTSET for a zero count, size or alignment; nothing to do while unchanged), free the old block (ReallyFree), round size + prefix up to the alignment, VirtualAlloc one committed block for all buffers (E_OUTOFMEMORY on failure), then carve it into m_lCount CMediaSample objects pushed on the free list, and clear m_bChanged
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?Alloc@CMemAllocator@@MAEJXZ -- 414 bytes verified against Fable.exe 0x00CAC640
// Leaf: ?Alloc@CMemAllocator@@MAEJXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CAC640, 414 bytes, thiscall plain `ret` (the protected virtual `HRESULT Alloc(void)`,
//   not an STDMETHOD), EH-framed (the CAutoLock, state 0).
// Identity: the body is strmbase's CMemAllocator::Alloc verbatim -- CBaseAllocator::Alloc inlined (m_lCount +0x38 / m_lSize
//   +0x40 / m_lAlignment +0x44 tests, VFW_E_SIZENOTSET 0x80040212, m_bChanged +0x4C), `if (m_pBuffer) ReallyFree();` (+0x60,
//   the landed CMemAllocator::ReallyFree 0x00CAA3C0), the alignment rounding, VirtualAlloc(NULL, m_lCount * lAlignedSize,
//   MEM_COMMIT, PAGE_READWRITE), and the CMediaSample constructor inlined into the 0x48-byte `new` (vtable 0x012BF6E0;
//   m_pBuffer = pNext + m_lPrefix, m_lActual = m_cbBuffer = m_lSize, m_pAllocator = this) with the inline CSampleList::Add.
//   It is the older DX9 SDK text: no size / prefix / overflow checks, and the CMediaSample constructor has no `length < 0`
//   test. Model: the landed CMemAllocator::SetProperties 0x00CAA290 strmbase model. The manifest label "sub_00cac640".
// Callees: EnterCriticalSection [0x0143FE0C] / LeaveCriticalSection [0x0143FE10] (CAutoLock), CMemAllocator::ReallyFree
//   0x00CAA3C0, VirtualAlloc [0x0143FD44], operator new 0x00BFEA1A.
// Layout: engine/CMediaSample.h and engine/CMemAllocator.h (kit C_DSHOWTAB_1), the classes with all their slots.
#define FABLE_RETAIL_CMEMALLOCATOR_ALLOC
#include "engine/CMediaSample.h"
#include "engine/CMemAllocator.h"
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, unsigned long size, unsigned long type, unsigned long protect);   // IAT 0x0143FD44
void* __cdecl operator new(unsigned int size);   // 0x00BFEA1A
void __cdecl operator delete(void* block);

inline CMediaSample::~CMediaSample()             // 0x00CAB6D0 expands it; its own copy stands at 0x00CA8FE0
{
    if (m_pMediaType) {
        DeleteMediaType(m_pMediaType);
    }
}

inline CMediaSample::CMediaSample(unsigned short* pName, CBaseAllocator* pAllocator, long* phr, unsigned char* pBuffer, long length)
    : m_pBuffer(pBuffer), m_cbBuffer(length), m_lActual(length), m_pMediaType(0), m_dwFlags(0), m_cRef(0), m_dwTypeSpecificFlags(0),
      m_dwStreamId(0), m_pAllocator(pAllocator)
{
}

inline long CBaseAllocator::Alloc()              // expanded below
{
    if (m_lCount <= 0 || m_lSize <= 0 || m_lAlignment <= 0) {
        return 0x80040212L;                      // VFW_E_SIZENOTSET
    }
    if (m_bChanged == 0) {
        return 1;                                // S_FALSE
    }
    return 0;
}

long CMemAllocator::Alloc()
{
    CAutoLock lck(this);
    long hr = CBaseAllocator::Alloc();
    if (hr < 0) {
        return hr;
    }
    if (hr == 1) {
        return 0;
    }
    if (m_pBuffer) {
        ReallyFree();
    }

    long lAlignedSize = m_lSize + m_lPrefix;
    if (m_lAlignment > 1) {
        long lRemainder = lAlignedSize % m_lAlignment;
        if (lRemainder != 0) {
            lAlignedSize += (m_lAlignment - lRemainder);
        }
    }

    m_pBuffer = (unsigned char*)VirtualAlloc(0, m_lCount * lAlignedSize, 0x1000, 0x04);   // MEM_COMMIT, PAGE_READWRITE
    if (m_pBuffer == 0) {
        return 0x8007000EL;                      // E_OUTOFMEMORY
    }

    unsigned char* pNext = m_pBuffer;
    CMediaSample* pSample;
    for (; m_lAllocated < m_lCount; m_lAllocated++, pNext += lAlignedSize) {
        pSample = new CMediaSample(0, this, &hr, pNext + m_lPrefix, m_lSize);
        if (pSample == 0) {
            return 0x8007000EL;
        }
        m_lFree.Add(pSample);
    }
    m_bChanged = 0;
    return 0;
}
