// CDefString::operator==(const char* text) const -- compares the string that TablePos names in the global table with a C string
// Leaf: ??8CDefString@@QBE_NPBD@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B3440, 90 bytes, thiscall, `ret 4`.
// Callee: CDefStringTable::GetStringAsCharArray(long) const 0x009D49F0 on GDefStringTable 0x013CA828.
// Shape: the inline member of engine/CDefString.h; the line in FableWin.pdb is in lib_definition_string.hpp, so it is pick-any. VC7.1 expands strcmp as a loop over two bytes.
// Fidelity: g_keepCDefStringEqual is scaffolding: it takes the member's address, so that VC7.1 emits the inline copy. It is no part of Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRINGTABLE_ASCHARARRAY
#define FABLE_RETAIL_CDEFSTRING_INLINE_EQ
#include <string.h>
#include "engine/CDefString.h"

bool (CDefString::*g_keepCDefStringEqual)(const char*) const = &CDefString::operator==;
