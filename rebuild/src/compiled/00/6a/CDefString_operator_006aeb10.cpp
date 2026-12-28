// CDefString::EqualsCaseInsensitive(const CCharString& text) const -- whether the def-table string equals a CCharString, ignoring case (_stricmp; a null string compares as "")
// Leaf: ?EqualsCaseInsensitive@CDefString@@QBE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AEB10, 50 bytes (+ int3 padding), thiscall `ret 4`.
// Identity (kit LF19_DEFSTRICMP_1): one PDB (FableWin): FableWin.pdb ?EqualsCaseInsensitive@CDefString@@QBE_NABVCCharString@@@Z (0x021F4A90), whose
//   body calls _stricmp (MSVCR100D import) where FableWin's ??8CDefString@@QBE_NABVCCharString@@@Z (0x01C4B100) calls a case-sensitive compare;
//   this body calls _stricmp (0x00BFEBA8), the landed ??8 0x004B7980 an inline strcmp. Single caller 0x00895411, CGameScriptInterface::
//   IsHeroPerformingExpression 0x008953A0; Ego_r's IsHeroPerformingExpression (0x008D1F20) expands the same compare as a _stricmp import call
//   (MSVCR100 IAT 0x0101F470). HEAD spelled it ??8CDefString@@QBE_NABVCCharString@@@Z, 0x004B7980's own name (a group-1 collision). The catalog
//   label "std::_Iterator_base12::_Getcont" is propagated and wrong.
// Callees: CDefStringTable::GetStringAsCharArray(long) @ 0x009D49F0 on the global table @ 0x013CA828, _stricmp @
//   0x00BFEBA8 (MSVCR71 import thunk; verified against the IAT slot 0x014400EC).
// Model: engine/CDefString.h (opt-in FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE_INLINE, the inline member: FableWin.pdb has its line in
//   lib_definition_string.hpp, 86, a header; HEAD had an out-of-line definition, NODUPLICATES), fable_string.h (CCharString::GetAsCharArray, NullChar 0x0129AAF4) and fable_definition_table.h (GDefStringTable 0x013CA828).
// Shape: `_stricmp(table.GetStringAsCharArray(TablePos), text.GetAsCharArray()) == 0` -- VC evaluates the right-hand argument
//   first (the null-case-first CCharString accessor, "" @ 0x0129AAF4), then the table call; `== 0` is `neg/sbb/inc`.
// Note: 0x004B7980 keeps ??8CDefString@@QBE_NABVCCharString@@@Z (strcmp intrinsic, 107 bytes; Ego_r 0x004BC7F0 + FableWin 0x01C4B100).
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRINGTABLE_ASCHARARRAY
#define FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE
#define FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE_INLINE
#include "fable_string.h"
#include "engine/CDefString.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so this object emits it out of line as a pick-any COMDAT
// (the form of 0x00485815). Internal to this file; never called.
bool (CDefString::* ReferenceEqualsCaseInsensitive())(const CCharString&) const
{
    return &CDefString::EqualsCaseInsensitive;
}
}
