// 009cc6f0 CBankFileEntryUpdateData::SetInfo
// Leaf: ?SetInfo@CBankFileEntryUpdateData@@AAEXABV?$CArray@D@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC6F0; Ego_r.pdb / FableWin.pdb ?SetInfo@CBankFileEntryUpdateData@@AAEXABV?$CArray@D@@@Z
// (private). Callees: operator delete[] 0x00BFEB1C, operator new[] 0x00BFEB22 (MSVCR71 import thunks), memcpy (intrinsic rep movs).
// Frees InfoBuffer (+0x08), clears InfoSize (+0x04, twice as the source does), then copies the array's bytes into a fresh buffer.
// The body is the header's inline SetInfo (engine/CBankFileEntryUpdateData.h, FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26), which the
// bank rows that expand it emit as pick-any copies; this row emits retail's one out-of-line copy through the scaffolding helper
// (rule-3 home change form (b), private member: explicit-instantiation address-of form).
#define FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_GETASCARRAY_START
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#include <stddef.h>
void __cdecl operator delete[](void* block);       // MSVCR71 import thunk 0x00BFEB1C (the lane <new> lacks it; as the landed row)
void* __cdecl operator new[](unsigned int size);   // MSVCR71 import thunk 0x00BFEB22
#include <string.h>
#include "engine/CBankFileEntryUpdateData.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline private member as this row's COMDAT; EXTRA_RULES 2026-11-20 form)
typedef void (CBankFileEntryUpdateData::*SetInfoPtr)(const CArray<char>&);
template<SetInfoPtr F> struct CAddressOfSetInfo { static SetInfoPtr Get() { return F; } };
template struct CAddressOfSetInfo<&CBankFileEntryUpdateData::SetInfo>;
}
