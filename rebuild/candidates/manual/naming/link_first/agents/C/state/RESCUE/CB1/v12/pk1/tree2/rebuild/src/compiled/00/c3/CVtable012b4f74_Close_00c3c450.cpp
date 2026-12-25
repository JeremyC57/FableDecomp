// CVtable_012b4f74::Close() -- on a live object: unregisters it from the global notification manager when both its registered bits are set, frees its owned buffer, then clears the state word
// Leaf: ?Release@CSalBufferBase@@UAEXXZ
// Naming (R1, 2026-12-24): the self was ?Close@CVtable_012b4f74@@UAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3C450, length 70 bytes (+ int3 padding).
// Callees: the platform object of CODA, 0x0143BB58 + 4 (vtable slot 1, `call [edx+4]`, the object pushed),
//          FreeBuffer 0x00C3C370 (__cdecl, forwards to the free hook held in 0x0139C980).
// Catalog label "CTCHeroStats::ProcessEventNotification" is a Ghidra guess: the body is slot 1 of
// the no-RTTI vtable 0x012B4F74 (slot 0 = the deleting destructor 0x00C33170, slot 2 = the setup
// method 0x00C3C4E0 that allocates the buffer through 0x00C3C360 and sets bit 1), and the
// destructor 0x00C33120 calls it directly before its base destructor. No class name survives
// (no complete-object locator), so the class is named after its vtable.
// Layout: +0x28 the owned buffer, +0x2c the state word (bit 1 = buffer owned, bits 2 and 3 =
// registered with the manager).
// Shape: the state word is loaded once for the zero test and both bit probes reuse that register
// (`mov ecx,eax ; shr ecx,2 ; test cl,1` then `shr eax,3 ; test al,1`): the probes are inline
// accessors returning `(unsigned char)(word >> n) & 1`. The buffer test after the virtual call
// re-reads memory (`test byte ptr [esi+2Ch],2`) -- a plain `& 2` on the member.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CCodaContext.h"
#include "engine/CodaMemory.h"
#include "engine/CSalBuffer.h"

// The remote buffer's owner: slot 1 of the object CODA.GetSal() returns takes the buffer. Name descriptive.
struct CRemoteBufferOwner {
    virtual void v00();
    virtual void ReleaseRemoteBuffer(CSalBufferBase* pBuffer);
};

void CSalBufferBase::Release()
{
    if (m_ffStatus != 0) {
        if ((bool)(unsigned char)((unsigned char)(m_ffStatus >> 2) & 1) && (bool)(unsigned char)((unsigned char)(m_ffStatus >> 3) & 1))
            ((CRemoteBufferOwner&)CODA.GetSal()).ReleaseRemoteBuffer(this);
        if ((m_ffStatus & 2) && m_Desc.pvData)
            CodaFree(m_Desc.pvData);
        m_ffStatus = 0;
    }
}
