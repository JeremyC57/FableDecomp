// NInventory::CCategory::CCategory(const CCategory&) -- the implicit copy constructor: intelligent pointer copy, item vector copy, def pointer copy (AddRef), then the plain members
// Leaf: ??0CCategory@NInventory@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2086, 82 bytes, `ret 4`; size-optimised TU.
// Name: Ego_r.pdb and FableWin.pdb both have ??0CCategory@NInventory@@QAE@ABV01@@Z.
// Identity: the callers are members and helpers of std::vector<NInventory::CCategory>: _M_insert_overflow 0x005C2C65, push_back 0x005C2D32, __uninitialized_copy 0x005C2929 and
//   __uninitialized_fill_n 0x005C2954; CTCInventoryBase::AddCategory 0x005C024A reaches them.
// Callees: CIntelligentPointer<CThing>::CIntelligentPointer(const CIntelligentPointer&) 0x004A9730, vector<NInventory::CItem>::vector(const vector&) 0x005C140E.
// Layout: engine/NInventory_CTCInventoryBase.h NInventory::CCategory (44 bytes; the PDB member names at the retail offsets).
// Form: the class declares no copy constructor; the function below only makes the compiler emit it. It is scaffolding, not retail.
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
void CopyCategory_005c2086(void* where, const TElement& other) { new (where) TElement(other); }
