// PKRASlaveObject::PKRASlaveObject(void* owner) -- construct a libpk RA slave object: its vtable (0x012B93D4) and the owner the completion slot reports to (+0x04)
// Leaf: ??0PKRASlaveObject@@QAE@PAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62E20, 18 bytes, thiscall `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],offset vtable ; mov [eax+4],ecx ; ret 4`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 442 "CVtable_012b93d4 0xC62E20 = PKRASlaveObject ctor"): 0x012B93D4 is the
//   table of the class in ".\PKRASlaveObject.cpp": slot 0 the deleting destructor 0x00C62F30, slot 1 0x00C62E40 (hands the
//   result to the +0x04 owner through 0x00C4C7A0, then deletes this). It ends there: the next word, 0x012B93DC, is the table of
//   PKRASlaveCallback (libpk/PKRASlaveCallback.h), which the constructor 0x00C62F50 stores. Callers 0x00C4CB81 and 0x00C62C94 (bound there as
//   ??0CSlaveObject_00c62c70@@QAE@PAX@Z). The landed CVtable_012b93d4 name is a placeholder; member names descriptive.
// Shape: no base constructor call (a root class); the argument is stored after the vtable.
#include "libpk/PKRASlaveObject.h"

PKRASlaveObject::PKRASlaveObject(void* owner)
    : m_pOwner((PKRACMasterObject*)owner)
{
}
