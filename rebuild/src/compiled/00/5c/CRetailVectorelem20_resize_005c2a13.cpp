// std::vector<NInventory::CItem>::resize(size_type new_size, const CItem& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEXIABVCItem@NInventory@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2A13, 73 bytes, thiscall `ret 8`; size-optimised TU.
// Identity (kit LF19_ELEM20RESIZE_1; was the stand-in ?resize@CRetailVector_elem20@@QAEXKABUSElement20@@@Z, shared with 0x0046ACCE): STLport 4.6
//   vector<NInventory::CItem>::resize(n, const T&) (both PDBs spell only the by-value form ?resize@..@@QAEXIVCItem@NInventory@@@Z, so this
//   spelling is descriptive). Element evidence: it is called from CPersistContext_TransferableVector<NInventory::CItem>::Resize 0x005C2A5C
//   (slot 1 of vftable 0x01253CA4, RTTI .?AV?$CPersistContext_TransferableVector@VCItem@NInventory@@@@) and from vector<CItem>::resize(n)
//   0x005C2AA9; its callees are vector<CItem>::erase 0x005C1ECC and _M_fill_insert 0x005C2831 (20-byte NInventory::CItem).
// Callees: erase(first, last) @ 0x005C1ECC (out of line), _M_fill_insert @ 0x005C2831 (still the stand-in CItemVector self at HEAD; follow-up
//   callee kit).
// Shape: the shared STLport body kept out of line (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE), explicitly instantiated; signed size.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED        // NInventory::CItem (0x14 bytes)
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<NInventory::CItem>::resize(std::vector<NInventory::CItem>::size_type, const NInventory::CItem&);
