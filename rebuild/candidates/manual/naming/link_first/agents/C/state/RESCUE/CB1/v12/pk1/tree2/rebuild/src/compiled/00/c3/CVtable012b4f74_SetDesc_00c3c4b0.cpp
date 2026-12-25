// CVtable_012b4f74::SetDesc(const SNotificationDesc* desc) -- give the backend audio source its notification descriptor: an already registered source re-applies it (slot 3), a fresh one sets it up (slot 2)
// Leaf: ?SetData@CSalBufferBase@@QAEHPBU_CBUFFERDESC@@@Z
// Naming (R1, 2026-12-24): the self was ?SetDesc@CVtable_012b4f74@@QAEJPBUSNotificationDesc@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C4B0, 18 bytes, thiscall with one stack argument left in place for the tail call
//   (`mov eax,[ecx+2Ch]; mov edx,[ecx]; shr eax,2; test al,1; je; jmp [edx+0Ch]; jmp [edx+8]`). One caller, 0x00C360F9.
// Identity (descriptive; libpk has no PDB or RTTI): the class named by its vtable 0x012B4F74 (landed Close 0x00C3C450 slot 1,
//   SetupEventNotification 0x00C3C4E0 slot 2); slot 3 is 0x00C3C4D0 (`mov eax,-9; ret 4`: the base cannot re-apply). The state
//   word +0x2C bit 2 is the landed model's IsRegisteredA. `SetDesc` is a descriptive name (NOTES).
// Extent: the catalog row ran through int3 padding into slot 3 (0x00C3C4D0, 8 bytes); see SPLITS.tsv.
#define FABLE_RETAIL_CSALBUFFERBASE_ISREMOTE
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"

int CSalBufferBase::SetData(const _CBUFFERDESC* pDesc)
{
    if ((unsigned char)(m_ffStatus >> 2) & 1)
        return SetRemoteDesc(*pDesc);
    return SetLocalDesc(*pDesc);
}
