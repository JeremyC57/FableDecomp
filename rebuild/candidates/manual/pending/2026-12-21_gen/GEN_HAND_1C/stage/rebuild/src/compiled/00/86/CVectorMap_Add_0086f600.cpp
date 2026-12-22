// CExpressionSet::Add(const CEntry& entry) -- insert the entry under its own type and re-sort the map
// Leaf: ?Add@CExpressionSet@@QAEXABVCEntry@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086F600, 114 bytes, thiscall `ret 4`.
// Identity: ?Add@CExpressionSet@@QAEXABVCEntry@1@@Z is in the PDB name sets. Retail order 0x0086F510, 0x0086F590, 0x0086F600, 0x0086F680 equals Ego_r's order
//   GetRandomExpression, TransferBinaryOut, Add, TransferBinaryIn; one CEntry const& argument whose first dword (Type) is the key. No direct caller.
// Callees: vector<pair<EExpressionType, CEntry> >::_M_insert_overflow 0x0086FC00, std::sort 0x008701D0.
// Shape: `Expressions.Insert(entry.Type, entry); Expressions.Sort();`, both expanded. _M_insert_overflow and __uninitialized_copy (__fastcall) are
//   visible in the TU and their copies equal 0x0086FC00 and 0x0086F290: with a declaration only, the pair temporary is spilled.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?Add@?$CVectorMap@JVCLongMapValue8@@V?$CKeyPairCompareLess@JVCLongMapValue8@@@@@@QAEXABVCLongMapValue8@@@Z.
#define FABLE_RETAIL_CEXPRESSIONSET_ADD_GETRANDOMEXPRESSION
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"

void CExpressionSet::Add(const CEntry& entry)
{
    Expressions.Insert(entry.Type, entry);
    Expressions.Sort();
}
