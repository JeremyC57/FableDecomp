// std::vector<NInventory::CCategory>::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCCategory@NInventory@@V?$allocator@VCCategory@NInventory@@@std@@@std@@IAEXPAVCCategory@NInventory@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 #pragma optimize("y", off) + ("s", on) (frame pointer and `leave`, size TU).
// Unit: `#pragma optimize("s", on)` with a frame pointer (`leave`).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2C65, length 177 bytes, `ret 14h`, size-optimised TU with a frame.
// Callees: malloc @ 0x00BFEA0E (0x2c-byte elements), __uninitialized_copy @ 0x005C2929 (__fastcall, twice),
// CCategory::CCategory(const CCategory&) @ 0x005C2086 (placement copy, null-tested), __uninitialized_fill_n
// @ 0x005C2954 (__fastcall), the vector's _M_clear @ 0x005C2C42 (landed under a propagated "OnReadFinished" label).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
typedef NInventory::CCategory TElement;
#pragma optimize("s", on)
template void std::vector<TElement>::_M_insert_overflow(TElement*, const TElement&, const std::__false_type&, unsigned int, bool);
