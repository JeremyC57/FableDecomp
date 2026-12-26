// CAmbientChannel::ReleaseHandle(CAmbientSource* source) -- when the handle at +0x4 is not negative, release it through the source's event manager (0x00C62150) virtual slot 22 and set the handle to -1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62180, length 48 bytes.
// The chunk label "CItem::GetItemThings" is propagated; named by its effect. Shape: `test edi,edi ; jl`, `push eax ; call`, `ret 4`.
// Leaf: ?ReleaseHandle@CAmbientChannel@@QAEXPAVCAmbientSource@@@Z
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ?ReleaseHandle@CHandleOwner_00c62180@@QAEXJ@Z; the class is the ambient channel of the landed caller 0x00C621B0.
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
#include "libpk/CAmbientTrigger.h"
struct CHandleTable_00c62180 {
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021();
    virtual void Release(long handle);             // slot 22 (+0x58)
};

void CAmbientChannel::ReleaseHandle(CAmbientSource* source)
{
    long handle = m_handle;
    if (handle >= 0) {
        ((CHandleTable_00c62180*)GetHandleTable(source))->Release(handle);
        m_handle = -1;
    }
}
