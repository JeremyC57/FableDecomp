// CParam_012b1b70::Visit(void* item) -- slot 0 of the libpk container visitor 0x012B1B70: purge the visited script host's unreferenced owners
// Leaf: ?Visit@CParam_012b1b70@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C088C0, 12 bytes, thiscall `ret 4`: `mov ecx,[esp+4] ; call CScriptHost::PurgeUnreferencedOwners ;
//   ret 4`; slot 0 of the 2-slot vtable 0x012B1B70 (slot 1 its scalar deleting destructor 0x00C09B20); int3 padding to 0x00C088D0.
// Identity (descriptive; libpk has no PDB or RTTI): the landed OnActivate 0x00C091A0 builds the vtable-only CParam_012b1b70 on the stack
//   (inline ctor 0x00C09B00 stores the table) and hands it to virtual slot 10 of the item container at +0x4, the for-each of the
//   container family; each item is passed to this slot, which is the only caller of PurgeUnreferencedOwners 0x00C0EC90. Same visitor
//   shape as libpk/PKCTRList.h CVtable_012b1c90 (Visit, virtual destructor); the member name follows it.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"

struct CParam_012b1b70 {                            // vtable 0x012B1B70 (no RTTI), 4 bytes: vptr only
    virtual void Visit(void* item);                 // slot 0
    virtual ~CParam_012b1b70();                     // slot 1: scalar deleting destructor 0x00C09B20
};

void CParam_012b1b70::Visit(void* item)
{
    static_cast<CScriptHost*>(item)->PurgeUnreferencedOwners();
}
