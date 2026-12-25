// Leaf: ?RemoveHandle@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z
// CAmbientTrigger::RemoveHandle(CAmbientSource* source) -- when the handle at +8 is not negative, remove it from the context's handle table (0x00C62440, a member getter) through virtual slot 22 and mark the handle -1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62500, length 48 bytes.
// Callees: GetHandleTable @ 0x00C62440, the table's slot 22. The chunk label "CItem::GetItemThings" is propagated (the sibling 0x00C62460 PlaceAt is landed); named by its effect.
// Shape: the handle is taken into a local (edi) before the test and pushed from the register after the call; `ret 4`.
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ?RemoveHandle@CHandleOwner_00c62500@@QAEXPAUSContext_00c62500@@@Z; the caller 0x00C62530 has this name already.
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
#include "libpk/CAmbientTrigger.h"
struct CHandleTable_00c62500 {
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void Remove(long handle);               // slot 22 (+0x58)
};

void CAmbientTrigger::RemoveHandle(CAmbientSource* source)
{
    long handle = m_handle;
    if (handle >= 0) {
        ((CHandleTable_00c62500*)GetHandleTable(source))->Remove(handle);
        m_handle = -1;
    }
}
