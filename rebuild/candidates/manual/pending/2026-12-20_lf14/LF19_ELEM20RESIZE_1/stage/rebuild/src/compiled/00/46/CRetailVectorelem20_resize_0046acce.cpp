// std::vector<CSoundBankEntry>::resize(size_type new_size, const CSoundBankEntry& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@QAEXIABVCSoundBankEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046ACCE, 73 bytes, thiscall `ret 8`; size-optimised TU.
// Identity (kit LF19_ELEM20RESIZE_1; was the stand-in ?resize@CRetailVector_elem20@@QAEXKABUSElement20@@@Z, shared with 0x005C2A13): STLport 4.6
//   vector<CSoundBankEntry>::resize(n, const T&) (the const-reference form retail's STLport uses; both PDBs spell the later by-value form
//   ?resize@..@@QAEXIVCSoundBankEntry@@@Z, so this spelling is descriptive: one-source caller binding). Element evidence: its only caller, the
//   one-argument resize(n) 0x0046ACA8 (?resize@?$vector@VCSoundBankEntry@@...@@QAEXI@Z), already binds this exact spelling; the callees are
//   vector<CSoundBankEntry>::erase 0x0046AD17 and _M_fill_insert 0x0046AD59 (20-byte CSoundBankEntry, Ego_r layout).
// Callees: erase(first, last) @ 0x0046AD17 (out of line, FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE), _M_fill_insert @ 0x0046AD59 (its
//   allocator-form spelling is not yet that row's self: the HEAD self lacks the allocator argument; follow-up callee kit).
// Shape: the shared STLport body `if (n < size()) erase(begin() + n, end()); else _M_fill_insert(end(), n - size(), x);` kept out of line
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE), explicitly instantiated; signed size (`cdq ; idiv`).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CSoundBankEntry>::resize(std::vector<CSoundBankEntry>::size_type, const CSoundBankEntry&);
