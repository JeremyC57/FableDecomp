// CDefString::ToWideString() const -- the string of the definition table, converted to wide characters
// Leaf: ?ToWideString@CDefString@@QBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00415D90, 50 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Source: inline member in lib_definition_string.hpp, line 67 (FableWin.pdb, display_engine.obj).
// Callees: CDefStringTable::GetString 0x009D49B0 on GDefStringTable 0x013CA828, CCharString::ToWideString 0x0099E480, ~CCharString 0x0099EAE0.
// Also in this object: CDefString::GetString 0x00415D70 and the conversion to CCharString 0x00415DD0, inline members of the same header
//   (lines 64 and 70); their rows include this file.
#define FABLE_RETAIL_CDEFSTRING_TOWIDESTRING_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CDefString.h"

// Fidelity: scaffolding, not retail. VC7.1 writes an inline member that is not a virtual one only into an object that uses it; the units of Fable.exe
//   that do are other rows. Internal to this TU; never called.
namespace {
CWideString (CDefString::* ReferenceToWideString())() const
{
    return &CDefString::ToWideString;
}

CCharString (CDefString::* ReferenceGetString())() const
{
    return &CDefString::GetString;
}

CCharString (CDefString::* ReferenceConversion())() const
{
    return &CDefString::operator CCharString;
}
}
