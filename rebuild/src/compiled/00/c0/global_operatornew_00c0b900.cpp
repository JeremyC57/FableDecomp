#pragma optimize("s",on)
// Leaf: ?FreeData@CString@@SIXPAUCStringData@@@Z
// CString::FreeData(CStringData* data) @ 0x00C0B900 -- give the block of a string back
// push ecx ; call 0x00BFE9BC ; pop ecx ; ret -- the pointer in ecx is handed to the scalar operator delete
// (0x00BFE9BC is the MSVCR71 ??3@YAXPAX@Z import thunk; the row was first landed as a copy of 0x004C73B0's
// allocator stand-in `operator_new` calling an invented `helper_bfeb1c`).

#define FABLE_RETAIL_CSTRING_FREEDATA
#include "engine/CString.h"
void __fastcall CString::FreeData(CStringData* data)
{
    ::operator delete(data);
}
