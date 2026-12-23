// PKRASlaveObject_Local::OnComplete(bool success, long flags) -- vtable slot 1 of the libpk buffered RA slave: on success copy the received bytes (+0x0C bytes from the buffer +0x14 at offset +0x10) to the caller's destination (+0x18), then report to the master object and delete this slave
// Leaf: ?OnComplete@PKRASlaveObject_Local@@UAEX_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62C30, 64 bytes (+ int3 padding), thiscall `ret 8`; slot 1 of the vtable
//   0x012B938C (word at 0x012B9390). The class: constructor 0x00C62C70, destructor 0x00C62BB0, buffer access 0x00C62C20.
// Callees: the inline memcpy intrinsic (`rep movsd` + `rep movsb`), 0x00C4C7A0 on the owner (PKRACMasterObject::
//   ReceiveObject, descriptive), the virtual deleting destructor = `delete this`.
// Name: libpk has no PDB; class and members are descriptive (libpk/PKRASlaveObject.h, after the file string ".\PKRASlaveObject_Local.cpp").
//   The slot overrides PKRASlaveObject::OnComplete 0x00C62E40.
// Shape: `this` in ebx; the byte flag tested once, the whole word passed on.
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)
class PKRACMasterObject {                           // the RA master the slave reports to (".\PKRACMasterObject.cpp")
public:
    void ReceiveObject(bool success);               // 0x00C4C7A0 (thiscall `ret 4`; catalog "RACMasterObject_ReceiveObject")
};
#include "libpk/PKRASlaveObject.h"

void PKRASlaveObject_Local::OnComplete(bool success, long flags)
{
    if (success)
        memcpy(m_pDest, m_pBuffer + m_offset, m_size);
    m_pOwner->ReceiveObject(success);
    delete this;
}