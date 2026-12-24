// class NInventory::CItem * __fastcall std::__copy_backward_ptrs<class NInventory::CItem *, class NInventory::CItem *>(class NInventory::CItem *, class NInventory::CItem *, class NInventory::CItem *, struct std::__false_type const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C1489.
// Leaf: ??$__copy_backward_ptrs@PAVCItem@NInventory@@PAV12@@std@@YIPAVCItem@NInventory@@PAV12@00ABU__false_type@0@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "engine/NInventory_CTCInventoryBase.h"
#include "stlport/fable_containers.h"
template NInventory::CItem * std::__copy_backward_ptrs<NInventory::CItem *, NInventory::CItem * >(NInventory::CItem *, NInventory::CItem *, NInventory::CItem *, const std::__false_type&);
